// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "DodgeballProjectile.generated.h"

UCLASS()
class MYFINALPROJECT_API ADodgeballProjectile : public AActor
{
	GENERATED_BODY()

public:

	ADodgeballProjectile();

	virtual void Tick(float DeltaTime) override;

	FORCEINLINE class UProjectileMovementComponent* GetProjectileMovementComponent() const
	{
		return ProjectileMovement;
	}

protected:

	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(
		UPrimitiveComponent* HitComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		FVector NormalImpulse,
		const FHitResult& Hit
	);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodgeball")
	float Damage = 25.0f;

private:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dodgeball", meta = (AllowPrivateAccess = "true"))
	class USphereComponent* SphereComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dodgeball", meta = (AllowPrivateAccess = "true"))
	class UProjectileMovementComponent* ProjectileMovement;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dodgeball", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ACharacter> TargetCharacterClass;
};
