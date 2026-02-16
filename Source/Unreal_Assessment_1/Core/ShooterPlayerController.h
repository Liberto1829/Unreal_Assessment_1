#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ShooterPlayerController.generated.h"

class UUserWidget;

UCLASS()
class UNREAL_ASSESSMENT_1_API AShooterPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AShooterPlayerController();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowMainMenu();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowHUD();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowGameOverScreen(bool bPlayerWon);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void RestartGame();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ReturnToMainMenu();

protected:
	void SetUIInputMode();
	void SetGameInputMode();
	void ClearCurrentWidget();
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> MainMenuWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;
	
	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UUserWidget* CurrentWidget;

	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UUserWidget* HUDWidget;
};
