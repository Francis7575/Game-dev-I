// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RestartWidget.generated.h"

/**
 * 
 */
UCLASS()
class MYFINALPROJECT_API URestartWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	// Click handlers. They must be UFUNCTIONS so OnClicked.AddDynamic can bind them	
	UFUNCTION()
	void OnRestartClicked();
	
	UFUNCTION()
	void OnExitClicked();
	
public:
	// Bound to the button with the same names in the widget blueprint 
	// OptionalWidget = true: a blueprint may leave a button out without a compile error
	UPROPERTY(meta = (BindWidget, OptionalWidget = true))
	class UButton* RestartButton;
	
	UPROPERTY(meta = (BindWidget, OptionalWidget = true))
	class UButton* ExitButton;
	
	// Called once when the widget is created (like BeginPlay); used to bind the buttons
	virtual void NativeOnInitialized() override;
};
