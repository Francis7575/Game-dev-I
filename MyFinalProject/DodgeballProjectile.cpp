// Fill out your copyright notice in the Description page of Project Settings.


#include "DodgeballProjectile.h"
#include "HealthComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Chaos/Deformable/ChaosDeformableCollisionsProxy.h"

// Sets default values
ADodgeballProjectile::ADodgeballProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Create the SphereComponent object
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere Collision"));

	// Set its radius to 35cm
	SphereComponent->SetSphereRadius(35.0F);
	
	// Set its Collision Preset to the Dodgeball preset we created
	SphereComponent->SetCollisionProfileName(FName("Dodgeball"));
	
	// Simulate physics
	SphereComponent->SetSimulatePhysics(false);
	
	// Simulation generates Hit events
	SphereComponent->SetNotifyRigidBodyCollision(true);
	
	// Listen to the onComponentHit event by binding it to a custom function for OnHit
	SphereComponent->OnComponentHit.AddDynamic(this, &ADodgeballProjectile::OnHit);
	
	// Set this Sphere Component as the root component, otherwise collision will not behave correctly
	RootComponent = SphereComponent;
	
	// Create the ProjectileMovement object
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Projectile Movement"));
	
	// Set the initial speed to 2200 units
	ProjectileMovement->InitialSpeed = 2200.0F;
	ProjectileMovement->MaxSpeed = 2200.0F;
	
	// Enable gravity
	ProjectileMovement->ProjectileGravityScale = 0.1F;
}	


// Called when the game starts or when spawned
void ADodgeballProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	// Set the lifespan of each ball to 5 seconds
	SetLifeSpan(5.0F);
	
}

void ADodgeballProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* otherActor, UPrimitiveComponent* otherComp,
	FVector NormalImpulse, const FHitResult& Hit)
{
	// Only react when we hit the target character class (the player)
	if (otherActor && TargetCharacterClass && otherActor->IsA(TargetCharacterClass))
	{
		// Ask the actor for its HealthComponent; nullptr means it doesn't have one
		UHealthComponent* HealthComponent = otherActor->FindComponentByClass<UHealthComponent>();
		if (HealthComponent != nullptr)
		{
			HealthComponent->LoseHealth(Damage);
		}
		// The dodgeball disappears after hitting the player
		Destroy();
	}
}

// Called every frame
void ADodgeballProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}