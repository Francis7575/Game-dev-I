// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UCLASS()
class MYFINALPROJECT_API AMovingPlatform : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMovingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(EditAnywhere, Category = "Moving Platform")
	FVector PlatformVelocity = FVector(100.0F, 0.0F, 0.0F);
	
	UPROPERTY(EditAnywhere, Category = "Moving Platform")
	float MoveDistance = 100.0F;
	
	FVector StartLocation;
	
	float GetDistanceMoved() const;
	void MovePlatform(float);
	bool ShouldPlatformReturn() const;
	
};
