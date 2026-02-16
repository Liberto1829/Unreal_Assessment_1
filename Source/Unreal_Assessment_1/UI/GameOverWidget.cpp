#include "GameOverWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "Unreal_Assessment_1/Core/ShooterPlayerController.h"

void UGameOverWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (RestartButton)
	{
		RestartButton->OnClicked.AddDynamic(this, &UGameOverWidget::OnRestartClicked);
	}

	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UGameOverWidget::OnMainMenuClicked);
	}
}

void UGameOverWidget::SetResult(bool bPlayerWon, int32 FinalScore)
{
	if (ResultText)
	{
		if (bPlayerWon)
		{
			ResultText->SetText(FText::FromString(TEXT("YOU WIN!")));
			ResultText->SetColorAndOpacity(FSlateColor(FLinearColor::Green));
		}
		else
		{
			ResultText->SetText(FText::FromString(TEXT("GAME OVER")));
			ResultText->SetColorAndOpacity(FSlateColor(FLinearColor::Red));
		}
	}

	if (FinalScoreText)
	{
		FinalScoreText->SetText(FText::FromString(FString::Printf(TEXT("Final Score: %d"), FinalScore)));
	}
}

void UGameOverWidget::OnRestartClicked()
{
	if (AShooterPlayerController* PC = Cast<AShooterPlayerController>(
		UGameplayStatics::GetPlayerController(this, 0)))
	{
		PC->RestartGame();
	}
}

void UGameOverWidget::OnMainMenuClicked()
{
	if (AShooterPlayerController* PC = Cast<AShooterPlayerController>(
		UGameplayStatics::GetPlayerController(this, 0)))
	{
		PC->ReturnToMainMenu();
	}
}
