
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "PauseWidget.h"
#include "DodgeballPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class MYFINALPROJECT_API ADodgeballPlayerController : public APlayerController
{
	GENERATED_BODY()
	
private:
	// The Restart (or win) widget currently on screen
	// UPROPERTY() with no tags keeps the garbage collector from deleting it
	UPROPERTY()
	class URestartWidget* RestartWidget;
	
	// The HUD widget instance created in BeginPlay	
	UPROPERTY()
	class UHUDWidget* HUDWidget;
	
	// Pause menu widget
	UPROPERTY()
	UPauseWidget* PauseWidget;
	
protected:
	// Creates the UI and binds to HealthComponent's delegates
	virtual void BeginPlay() override;
	
	// Sets up keyboard input
	virtual void SetupInputComponent() override;
public:
	// Which Widget Blueprints to spawn; set in BP_DodgeballPlayerController's Class Defaults
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class URestartWidget> BP_RestartWidget;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class URestartWidget> BP_WinWidget;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UHUDWidget> BP_HUDWidget;
	
	// Pause menu Blueprint
	UPROPERTY(EditDefaultsOnly, Category = "Pause Menu")
	TSubclassOf<UPauseWidget> BP_PauseWidget;
	
	void TogglePause();

	UFUNCTION(BlueprintCallable, Category = "Pause Menu")
	void ResumeGame();

	// Bound to HealthComponent::OnDeath, so it must be a UFUNCTION
	UFUNCTION()
	void ShowRestartWidget();
	
	// Called WinPoint when the player reaches it
	UFUNCTION() 
	void ShowWinWidget();
	
	// Called by the Restart button: removes the widget and returns control to the game
	void HideRestartWidget();
	
	// Receives health updates.
	UFUNCTION()
	void UpdateHealthPercent(float HealthPercent);
	
	// Receives coin count updates.
	UFUNCTION()
	void UpdateCoinCount(int32 CollectedCoins, int32 TotalCoins);

};
