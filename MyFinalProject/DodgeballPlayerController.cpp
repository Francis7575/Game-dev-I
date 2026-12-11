// Fill out your copyright notice in the Description page of Project Settings.

#include "DodgeballPlayerController.h"
#include "RestartWidget.h"
#include "HealthComponent.h"
#include "HUDWidget.h"
#include "CoinCounter.h"
#include "PauseWidget.h"
#include "InputCoreTypes.h"

void ADodgeballPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Create the HUD and display it on screen.
	if (BP_HUDWidget != nullptr)
	{
		HUDWidget = CreateWidget<UHUDWidget>(this, BP_HUDWidget);

		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}

	// Get the pawn currently controlled by this controller.
	if (APawn* MyPawn = GetPawn())
	{
		// Find and connect the HealthComponent.
		if (UHealthComponent* Health =
			MyPawn->FindComponentByClass<UHealthComponent>())
		{
			// Listen for health changes.
			Health->OnHealthChanged.AddDynamic(
				this,
				&ADodgeballPlayerController::UpdateHealthPercent
			);

			// Listen for player death.
			Health->OnDeath.AddDynamic(
				this,
				&ADodgeballPlayerController::ShowRestartWidget
			);
		}

		// Find and connect the CoinCounter component.
		if (UCoinCounter* CoinCounter =
			MyPawn->FindComponentByClass<UCoinCounter>())
		{
			// Listen for coin count changes.
			CoinCounter->OnCoinCountChanged.AddDynamic(
				this,
				&ADodgeballPlayerController::UpdateCoinCount
			);

			// Display the initial coin count.
			if (HUDWidget)
			{
				HUDWidget->UpdateCoinCount(
					CoinCounter->GetCollectedCoins(),
					CoinCounter->GetTotalCoins()
				);
			}
		}
	}
}



// Game over: pause, switch to UI-only input with a mouse cursor, and show the restart widget
void ADodgeballPlayerController::ShowRestartWidget()
{
	if (BP_RestartWidget != nullptr)
	{
		// pause game when this menu shows up
		SetPause(true);
		// when menu shows up, only UI should get input
		SetInputMode(FInputModeUIOnly());
		// User will need a cursor to select button 
		bShowMouseCursor = true;
		// create the widget that selected in controller's blueprint details 
		// this means that such widget belongs to the player controller
		RestartWidget = CreateWidget<URestartWidget>(this, BP_RestartWidget);
		RestartWidget->AddToViewport();
	}
}

// Victory: same as ShowRestartWidget but spawns BP_WinWidget
// It is stored in RestartWidget so HideRestartWidget works for both screens
void ADodgeballPlayerController::ShowWinWidget()
{
	if (BP_WinWidget != nullptr)
	{
		SetPause(true);
		SetInputMode(FInputModeUIOnly());
		bShowMouseCursor = true;
		RestartWidget = CreateWidget<URestartWidget>(this, BP_WinWidget);
		RestartWidget->AddToViewport();
	}
}


// Undo ShowRestartWidget: remove the widget, unpause, and give input back to the game
void ADodgeballPlayerController::HideRestartWidget()
{
	if (RestartWidget != nullptr)
	{
		RestartWidget->RemoveFromParent();
		// RestartWidget = nullptr;
		SetPause(false);
		SetInputMode(FInputModeGameOnly());
		bShowMouseCursor = false;
	}
}

// Forward the new health percentage to the HUD (if it was created)
void ADodgeballPlayerController::UpdateHealthPercent(float HealthPercent)
{
	if (HUDWidget != nullptr)
	{
		HUDWidget-> UpdateHealthPercent(HealthPercent);
	}
}

// Receives updated coin values and forwards them to the HUD.
void ADodgeballPlayerController::UpdateCoinCount(
	int32 CollectedCoins,
	int32 TotalCoins)
{
	if (HUDWidget)
	{
		HUDWidget->UpdateCoinCount(CollectedCoins, TotalCoins);
	}
}

void ADodgeballPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	FInputKeyBinding& PauseKeyBinding =
		InputComponent->BindKey(
			EKeys::P,
			IE_Pressed,
			this,
			&ADodgeballPlayerController::TogglePause
		);

	// Allow P to work while paused
	PauseKeyBinding.bExecuteWhenPaused = true;
}


void ADodgeballPlayerController::TogglePause()
{
	// Don't pause if restart or victory screen is showing
	if (RestartWidget != nullptr)
	{
		return;
	}

	if (IsPaused())
	{
		ResumeGame();
		return;
	}

	if (BP_PauseWidget != nullptr)
	{
		PauseWidget = CreateWidget<UPauseWidget>(
	this,
		BP_PauseWidget
		);	

		if (PauseWidget)
		{
			PauseWidget->AddToViewport();

			SetPause(true);

			bShowMouseCursor = true;

			SetInputMode(FInputModeGameAndUI());
		}
	}
}


void ADodgeballPlayerController::ResumeGame()
{
	if (PauseWidget)
	{
		PauseWidget->RemoveFromParent();
		PauseWidget = nullptr;
	}

	SetPause(false);

	bShowMouseCursor = false;

	SetInputMode(FInputModeGameOnly());
}