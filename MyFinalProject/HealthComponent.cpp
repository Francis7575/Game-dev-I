// Fill out your copyright notice in the Description page of Project Settings.

#include "HealthComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
}

// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();

	// Every life starts with full health
	Health = FullHealth;
	
}


// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UHealthComponent::LoseHealth(float Amount)
{
	// Validate health and damage values
	if (FullHealth <= 0.0f || Amount <= 0.0f)
	{
		return;
	}

	// Don't apply damage after death
	if (Health <= 0.0f)
	{
		return;
	}

	// Reduce health
	Health = FMath::Clamp(Health - Amount, 0.0f, FullHealth);

	// Play damage sound
	if (DamageSound)
	{
		UGameplayStatics::PlaySound2D(
			this,
			DamageSound
		);
	}

	// Update HUD
	OnHealthChanged.Broadcast(Health / FullHealth);

	// Check whether the player has died
	if (Health <= 0.0f)
	{
		OnDeath.Broadcast();
	}
}