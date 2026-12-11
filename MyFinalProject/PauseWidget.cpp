#include "PauseWidget.h"
#include "Components/Button.h"
#include "DodgeballPlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

void UPauseWidget::OnResumeClicked()
{
	ADodgeballPlayerController* PlayerController =
		Cast<ADodgeballPlayerController>(GetOwningPlayer());

	if (PlayerController)
	{
		PlayerController->ResumeGame();
	}
}

void UPauseWidget::OnExitClicked()
{
	UKismetSystemLibrary::QuitGame(
		GetWorld(),
		nullptr,
		EQuitPreference::Quit,
		true
	);
}

void UPauseWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (ResumeButton)
	{
		ResumeButton->OnClicked.AddDynamic(
			this,
			&UPauseWidget::OnResumeClicked
		);
	}

	if (ExitButton)
	{
		ExitButton->OnClicked.AddDynamic(
			this,
			&UPauseWidget::OnExitClicked
		);
	}
}