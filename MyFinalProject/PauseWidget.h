// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseWidget.generated.h"

/**
 * 
 */
UCLASS()
class MYFINALPROJECT_API UPauseWidget : public UUserWidget
{
	GENERATED_BODY()

protected:

	UFUNCTION()
	void OnResumeClicked();

	UFUNCTION()
	void OnExitClicked();

public:

	UPROPERTY(meta = (BindWidget, OptionalWidget = true))
	class UButton* ResumeButton;

	UPROPERTY(meta = (BindWidget, OptionalWidget = true))
	class UButton* ExitButton;

	virtual void NativeOnInitialized() override;
};
