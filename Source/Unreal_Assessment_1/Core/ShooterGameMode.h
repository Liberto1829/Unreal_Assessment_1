#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ShooterGameMode.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTimerUpdated, float, TimeSeconds);

class AEnemyCharacter;

UCLASS()
class UNREAL_ASSESSMENT_1_API AShooterGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AShooterGameMode();
	
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void OnEnemyKilled();
	
	UFUNCTION(BlueprintCallable, Category = "Game Rules")
	void AddScore(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Game Rules")
	void OnPlayerDeath();

	UFUNCTION(BlueprintCallable, Category = "Game Rules")
	void CheckWinCondition();

	UFUNCTION(BlueprintCallable, Category = "Game Rules")
	void EndGame(bool bPlayerWon);
	
	UPROPERTY(BlueprintReadOnly, Category = "Game Rules")
	int32 CurrentScore = 0;
	
	UPROPERTY(BlueprintReadOnly, Category = "Timer")
	float ElapsedGameTime = 0.f;

	UPROPERTY(BlueprintAssignable, Category = "Game Rules")
	FOnScoreChanged OnScoreChanged;

	UPROPERTY(BlueprintAssignable, Category = "Timer")
	FOnTimerUpdated OnTimerUpdated;
	
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadOnly, Category = "Game Rules")
	bool bGameOver;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Game Rules")
	int32 ScoreToWin = 15;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Difficulty")
	float DifficultyScaleRate = 0.15f;

	UPROPERTY(BlueprintReadOnly, Category = "Difficulty")
	float CurrentDifficultyMultiplier = 1.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Difficulty")
	float DifficultyIncreaseInterval = 30.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	TSubclassOf<AEnemyCharacter> EnemyClass;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	float BaseSpawnInterval = 8.f;

	UPROPERTY(EditDefaultsOnly, Category = "Spawning")
	int32 MaxEnemiesAlive = 10;

	UPROPERTY(BlueprintReadOnly, Category = "Spawning")
	int32 CurrentEnemyCount = 0;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;
	
	FTimerHandle DifficultyTimerHandle;
	FTimerHandle GameClockHandle;
	FTimerHandle SpawnTimerHandle;

	void IncreaseDifficulty();
	void TickGameClock();
	void SpawnEnemyWave();

	TArray<AActor*> GetSpawnPoints() const;
};
