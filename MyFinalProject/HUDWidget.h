// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HUDWidget.generated.h"

/**
 * 
 */
UCLASS()
class MYFINALPROJECT_API UHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public: 
	// Bound to Progress Bar named "HealthBar" in the Widget Blueprint
	// BindWidget (not optional) makes the blueprint fail to compile if its missing.
	UPROPERTY(meta=(BindWidget))
	class UProgressBar* HealthBar;
	
	// Bound to Text Block named "HealthText"
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* HealthText;
	
	// Reference to the collected coins Text Block.
	UPROPERTY(meta = (BindWidget))
	UTextBlock* CollectedCoinsText;

	// Reference to the total coins Text Block.
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TotalCoinsText;

	// Updates the health bar percentage.
	void UpdateHealthPercent(float HealthPercent);

	// Updates the collected and total coin count.
	UFUNCTION(BlueprintCallable, Category = "Coins")
	void UpdateCoinCount(int32 CollectedCoins, int32 TotalCoins);
};
