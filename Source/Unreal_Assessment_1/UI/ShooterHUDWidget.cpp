#include "ShooterHUDWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/GameplayStatics.h"
#include "Slate/SlateBrushAsset.h"
#include "Unreal_Assessment_1/Core/ShooterGameMode.h"
#include "Unreal_Assessment_1/Player/ShooterCharacter.h"

class AShooterGameMode;
class AShooterCharacter;

void UShooterHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	AShooterCharacter* Player = Cast<AShooterCharacter>(
		UGameplayStatics::GetPlayerCharacter(this, 0));
	if (Player)
	{
		Player->OnHealthChanged.AddDynamic(this, &UShooterHUDWidget::UpdateHealth);
		Player->OnAmmoChanged.AddDynamic(this, &UShooterHUDWidget::UpdateAmmo);
		Player->OnReloadChanged.AddDynamic(this, &UShooterHUDWidget::UpdateReloadState);

		// Set initial values
		UpdateHealth(Player->GetHealthPercent());
		UpdateAmmo(Player->CurrentAmmo, Player->MaxAmmo);
		UpdateReloadState(false);
	}

	AShooterGameMode* GM = Cast<AShooterGameMode>(
		UGameplayStatics::GetGameMode(this));
	if (GM)
	{
		GM->OnScoreChanged.AddDynamic(this, &UShooterHUDWidget::UpdateScore);
		GM->OnTimerUpdated.AddDynamic(this, &UShooterHUDWidget::UpdateTimer);

		// Set initial values
		UpdateScore(GM->CurrentScore);
		UpdateTimer(GM->ElapsedGameTime);
	}
}

void UShooterHUDWidget::NativeDestruct()
{
	AShooterCharacter* Player = Cast<AShooterCharacter>(
		UGameplayStatics::GetPlayerCharacter(this, 0));
	if (Player)
	{
		Player->OnHealthChanged.RemoveDynamic(this, &UShooterHUDWidget::UpdateHealth);
		Player->OnAmmoChanged.RemoveDynamic(this, &UShooterHUDWidget::UpdateAmmo);
		Player->OnReloadChanged.RemoveDynamic(this, &UShooterHUDWidget::UpdateReloadState);
	}

	AShooterGameMode* GM = Cast<AShooterGameMode>(
		UGameplayStatics::GetGameMode(this));
	if (GM)
	{
		GM->OnScoreChanged.RemoveDynamic(this, &UShooterHUDWidget::UpdateScore);
		GM->OnTimerUpdated.RemoveDynamic(this, &UShooterHUDWidget::UpdateTimer);
	}

	Super::NativeDestruct();
}

void UShooterHUDWidget::UpdateHealth(float Percent)
{
	if (HealthBar)
	{
		HealthBar->SetPercent(Percent);

		// Color coding: green -> yellow -> red
		FLinearColor BarColor;
		if (Percent > 0.5f)
		{
			BarColor = FLinearColor::LerpUsingHSV(FLinearColor::Yellow, FLinearColor::Green,
				(Percent - 0.5f) * 2.0f);
		}
		else
		{
			BarColor = FLinearColor::LerpUsingHSV(FLinearColor::Red, FLinearColor::Yellow,
				Percent * 2.0f);
		}
		HealthBar->SetFillColorAndOpacity(BarColor);
	}
}

void UShooterHUDWidget::UpdateAmmo(int32 Current, int32 Max)
{
	if (AmmoText)
	{
		AmmoText->SetText(FText::FromString(FString::Printf(TEXT("%d / %d"), Current, Max)));
	}
}

void UShooterHUDWidget::UpdateReloadState(bool bReloading)
{
	if (AmmoText && bReloading)
	{
		AmmoText->SetText(FText::FromString(TEXT("---")));
	}
}

void UShooterHUDWidget::UpdateScore(int32 Score)
{
	if (ScoreText)
	{
		ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), Score)));
	}
}

void UShooterHUDWidget::UpdateTimer(float TimeSeconds)
{
	if (TimerText)
	{
		int32 Minutes = FMath::FloorToInt(TimeSeconds / 60.0f);
		int32 Seconds = FMath::FloorToInt(FMath::Fmod(TimeSeconds, 60.0f));
		TimerText->SetText(FText::FromString(FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds)));
	}
}
