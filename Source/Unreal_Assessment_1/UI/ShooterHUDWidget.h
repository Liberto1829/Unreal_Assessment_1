#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShooterHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UImage;

UCLASS()
class UNREAL_ASSESSMENT_1_API UShooterHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	UProgressBar* HealthBar;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* AmmoText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ScoreText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TimerText;

	UPROPERTY(meta = (BindWidget))
	UImage* MiniMapImage;

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateHealth(float Percent);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateAmmo(int32 Current, int32 Max);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateScore(int32 Score);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateTimer(float TimeSeconds);

	UFUNCTION()
	void UpdateReloadState(bool bReloading);
};
