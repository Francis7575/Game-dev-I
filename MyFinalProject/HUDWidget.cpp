// Fill out your copyright notice in the Description page of Project Settings.

#include "HUDWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

// Called by the player controller whenever HealthComponent broadcasts OnHealthChanged
void UHUDWidget::UpdateHealthPercent(float HealthPercent)
{
	// Update the health bar
	HealthBar->SetPercent(HealthPercent);
	
	// Update the percentage text
	HealthText->SetText(FText::AsPercent(HealthPercent));
	
}

// Called by the player controller whenever the coin count changes.
void UHUDWidget::UpdateCoinCount(int32 CollectedCoins, int32 TotalCoins)
{	
	// Update the collected coins text.
	CollectedCoinsText->SetText(
		FText::AsNumber(CollectedCoins)
	);

	// Update the total coins text.
	TotalCoinsText->SetText(
		FText::AsNumber(TotalCoins)
	);
}