// Fill out your copyright notice in the Description page of Project Settings.

#include "RestartWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/Button.h"
#include "DodgeballPlayerController.h"

void URestartWidget::OnRestartClicked()
{
	// The widget's owning player is the Player Controller that created it
	ADodgeballPlayerController* PlayerController = Cast<ADodgeballPlayerController>(GetOwningPlayer());
	if (PlayerController != nullptr)
	{	
		PlayerController->HideRestartWidget();
	}
	// GetCurrentLevelName returns an FString; * converts it for the FName constructor	
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
}

void URestartWidget::OnExitClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, true);
}

void URestartWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	// Bind each button's OnClicked delegate to its handler
	if (RestartButton != nullptr)
		RestartButton->OnClicked.AddDynamic(this, &URestartWidget::OnRestartClicked);
	if (ExitButton != nullptr)
		ExitButton->OnClicked.AddDynamic(this, &URestartWidget::OnExitClicked);
}