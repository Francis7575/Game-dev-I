// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Coin.generated.h"

UCLASS()
class MYFINALPROJECT_API ACoin : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACoin();

protected:
	// Sphere collision component that detects when the player touches the coin
	UPROPERTY(VisibleAnywhere)
	class USphereComponent* SphereComponent;
	
	// Rotation speed exposed to the Unreal Engine editor
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coin")
	float RotationSpeed = 500.0f;
	
	// Coin collection sound
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coin|Audio")
	USoundBase* CoinCollectSound;

	// Function called every frame to rotate the coin
	virtual void Tick(float DeltaTime) override;
	
	// Function called when another actor begins overlapping the sphere
	UFUNCTION()
	void OnOverlapBegin(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);
};
