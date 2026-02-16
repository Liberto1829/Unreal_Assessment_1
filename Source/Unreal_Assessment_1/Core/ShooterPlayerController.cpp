#include "ShooterPlayerController.h"
#include "ShooterGameMode.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Unreal_Assessment_1/UI/GameOverWidget.h"

AShooterPlayerController::AShooterPlayerController()
{
}

void AShooterPlayerController::BeginPlay()
{
	Super::BeginPlay();

	ShowHUD();
}

void AShooterPlayerController::ShowMainMenu()
{
	ClearCurrentWidget();

	if (MainMenuWidgetClass)
	{
		CurrentWidget = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);
		if (CurrentWidget)
		{
			CurrentWidget->AddToViewport();
			SetUIInputMode();
		}
	}
}

void AShooterPlayerController::ShowHUD()
{
	ClearCurrentWidget();

	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UUserWidget>(this, HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
			SetGameInputMode();
		}
	}
}

void AShooterPlayerController::ShowGameOverScreen(bool bPlayerWon)
{
	if (GameOverWidgetClass)
	{
		CurrentWidget = CreateWidget<UUserWidget>(this, GameOverWidgetClass);
		if (CurrentWidget)
		{
			CurrentWidget->AddToViewport(10);

			if (UGameOverWidget* GameOverWidget = Cast<UGameOverWidget>(CurrentWidget))
			{
				AShooterGameMode* GM = Cast<AShooterGameMode>(UGameplayStatics::GetGameMode(this));
				if (GM)
				{
					int32 FinalScore = GM->CurrentScore;
					GameOverWidget->SetResult(bPlayerWon, FinalScore);
				}
			}

			SetUIInputMode();
		}
	}
}

void AShooterPlayerController::RestartGame()
{
	ClearCurrentWidget();
	if (HUDWidget)
	{
		HUDWidget->RemoveFromParent();
		HUDWidget = nullptr;
	}

	UGameplayStatics::OpenLevel(this, FName(*GetWorld()->GetName()), true);
}

void AShooterPlayerController::ReturnToMainMenu()
{
	UGameplayStatics::OpenLevel(this, FName("MainMenu_Map"), true);
}

void AShooterPlayerController::SetUIInputMode()
{
	FInputModeUIOnly InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
	SetShowMouseCursor(true);
}

void AShooterPlayerController::SetGameInputMode()
{
	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);
	SetShowMouseCursor(false);
}

void AShooterPlayerController::ClearCurrentWidget()
{
	if (CurrentWidget)
	{
		CurrentWidget->RemoveFromParent();
		CurrentWidget = nullptr;
	}
}
