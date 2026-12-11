// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Sound/SoundBase.h"
#include "EnemyCharacter.generated.h"

UCLASS()
class MYFINALPROJECT_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyCharacter();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	// Change the rotation of the character to face the given actor
	bool LookAtActor(AActor* TargetActor);
	
	// The class used to spawn a dodgeball object
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Dodgeball)
	TSubclassOf<class ADodgeballProjectile> DodgeballClass;
	
	// Sound played whenever the enemy throws a dodgeball
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Settings|Audio")
	USoundBase* ThrowSound;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	void ThrowDodgeBall();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy Settings")
	float ThrowingDistance = 1500.0F;
	
	// Whether the enemy can see the player this frame
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = LookAt, meta = (AllowPrivateAccess = "true"))
	bool bCanSeePlayer = false;
	
	// Whether the enemy can see the player last frame
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = LookAt, meta = (AllowPrivateAccess = "true"))
	bool bPreviousCanSeePlayer = false;
	
	FTimerHandle ThrowTimerHandle;
	float ThrowingInterval = 3.0F;
	float ThrowingDelay = 1.0F;

private: 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = LookAt, meta = (AllowPrivateAccess = "true"))
	class USceneComponent* SightSource;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = LookAt, meta = (AllowPrivateAccess = "true"))
	FRotator LookAtRotation;
};
