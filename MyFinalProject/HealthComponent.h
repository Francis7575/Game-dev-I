// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

// Delegate types this component broadcasts
// "Dynamic multicast" = many listeners can bind, and the bound functions must be UFunctions

// OnHealthChanged sends one value: the remaining health as a 0... 1 percentage
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, HealthPercent);

// OnDeath sends nothing; it only announces that health reached 0
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnDeath);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class MYFINALPROJECT_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UHealthComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// The owner's maximum (starting) amount of health points
	UPROPERTY(EditDefaultsOnly, Category = Health) 
	float FullHealth = 100.0f;
	
	// The owner's current amount of health points (reset to FullHealth in BeginPlay)
	UPROPERTY(VisibleAnywhere, Category = Health)
	float Health;
	
	// Sound played whenever the player loses health
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health|Audio")
	USoundBase* DamageSound;
	
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Take health points from its owner
	void LoseHealth(float amount);
	
	// Broadcast every time health changes
	// listeners receive Health / FullHealth
	// BlueprintAssignable as well so Blueprint can bind to it too
	UPROPERTY(BlueprintAssignable, Category = Health);
	FOnHealthChanged OnHealthChanged;
	
	// Broadcast once when health reaches 0 (the Player controller shows the Restart widget)
	UPROPERTY(BlueprintAssignable, Category = Health)
	FOnDeath OnDeath;
	
};
