// Fill out your copyright notice in the Description page of Project Settings.

#include "EnemyCharacter.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "TimerManager.h"
#include "DodgeballProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "DodgeballFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	SightSource = CreateDefaultSubobject<USceneComponent>(TEXT("SightSource"));
	SightSource->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void AEnemyCharacter::ThrowDodgeBall()
{
	if (DodgeballClass == nullptr)
	{
		return;
	}

	FVector ForwardVector = GetActorForwardVector();
	float SpawnDistance = 150.0F;

	FVector SpawnLocation =
		GetActorLocation() + (ForwardVector * SpawnDistance);

	// Set the spawn transform
	FTransform SpawnTransform(GetActorRotation(), SpawnLocation);

	// Spawn the dodgeball using deferred spawning
	ADodgeballProjectile* Projectile =
		GetWorld()->SpawnActorDeferred<ADodgeballProjectile>(
			DodgeballClass,
			SpawnTransform
		);

	if (Projectile)
	{
		Projectile->GetProjectileMovementComponent()->InitialSpeed = 2200.0F;

		Projectile->FinishSpawning(SpawnTransform);
		
		// Play throwing sound when the projectile is successfully spawned
		if (ThrowSound)
		{
			UGameplayStatics::PlaySoundAtLocation(
				this,
				ThrowSound,
				GetActorLocation()
			);
		}
	}
}

// Called every frame
void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Fetch the character currently being controlled by the player
	ACharacter* PlayerCharacter = 
		UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	
	// Check whether the player exists
	if (PlayerCharacter)
	{
		// Calculate the distance between the enemy and player
		float DistanceToPlayer = FVector::Dist(
			GetActorLocation(),
			PlayerCharacter->GetActorLocation()
		);

		// Only look at the player if they are within throwing distance
		if (DistanceToPlayer <= ThrowingDistance)
		{
			bCanSeePlayer = LookAtActor(PlayerCharacter);
		}
		else
		{
			bCanSeePlayer = false;
		}
	}
	else
	{
		bCanSeePlayer = false;
	}

	// Check whether visibility has changed
	if (bCanSeePlayer != bPreviousCanSeePlayer)
	{
		// Start throwing dodgeballs
		if (bCanSeePlayer)
		{
			GetWorldTimerManager().SetTimer(
				ThrowTimerHandle,
				this,
				&AEnemyCharacter::ThrowDodgeBall,
				ThrowingInterval,
				true,
				ThrowingDelay
			);
		}
		// Stop throwing dodgeballs
		else
		{
			GetWorldTimerManager().ClearTimer(ThrowTimerHandle);
		}
	}

	bPreviousCanSeePlayer = bCanSeePlayer;
}

// Called to bind functionality to input
void AEnemyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

bool AEnemyCharacter::LookAtActor(AActor* TargetActor)
{
	// If TargetActor is nullptr, no valid actor to check
	if (TargetActor == nullptr)
		return false;
	
	// add the IgnoreActors including Enemy and Target
	const TArray<const AActor*> IgnoreActors = {this, TargetActor};
	
	if (UDodgeballFunctionLibrary::CanSeeActor(GetWorld(), SightSource->GetComponentLocation(), TargetActor, IgnoreActors))
	{
	FVector Start = GetActorLocation();
	FVector End = TargetActor->GetActorLocation();
	// Calculate the required rotation for the start point to face the end point here
	LookAtRotation = UKismetMathLibrary::FindLookAtRotation(Start, End);
		
	// 	// Set the enemy character's rotation to that rotation
		SetActorRotation(FRotator(GetActorRotation().Pitch, LookAtRotation.Yaw, GetActorRotation().Roll));
		return true;
	}
	return false;
}