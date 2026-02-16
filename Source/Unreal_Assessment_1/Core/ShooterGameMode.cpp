#include "ShooterGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "ShooterPlayerController.h"
#include "TimerManager.h"
#include "Unreal_Assessment_1/Enemies/EnemyCharacter.h"

AShooterGameMode::AShooterGameMode()
{
}

void AShooterGameMode::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(GameClockHandle, this,
		&AShooterGameMode::TickGameClock, 1.0f, true);

	GetWorldTimerManager().SetTimer(DifficultyTimerHandle, this,
		&AShooterGameMode::IncreaseDifficulty, DifficultyIncreaseInterval, true);

	GetWorldTimerManager().SetTimer(SpawnTimerHandle, this,
		&AShooterGameMode::SpawnEnemyWave, BaseSpawnInterval, true, 3.0f);
}

void AShooterGameMode::AddScore(int32 Points)
{
	if (bGameOver) return;

	CurrentScore += Points;
	OnScoreChanged.Broadcast(CurrentScore);
	CheckWinCondition();
}

void AShooterGameMode::OnPlayerDeath()
{
	if (bGameOver) return;
	EndGame(false);
}

void AShooterGameMode::CheckWinCondition()
{
	if (CurrentScore >= ScoreToWin)
	{
		EndGame(true);
	}
}

void AShooterGameMode::EndGame(bool bPlayerWon)
{
	if (bGameOver) return;

	bGameOver = true;

	GetWorldTimerManager().ClearTimer(DifficultyTimerHandle);
	GetWorldTimerManager().ClearTimer(GameClockHandle);
	GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

	if (AShooterPlayerController* PC = Cast<AShooterPlayerController>(
		UGameplayStatics::GetPlayerController(this, 0)))
	{
		PC->ShowGameOverScreen(bPlayerWon);
	}
}

void AShooterGameMode::OnEnemyKilled()
{
	CurrentEnemyCount = FMath::Max(0, CurrentEnemyCount - 1);
	AddScore(1);
}

void AShooterGameMode::IncreaseDifficulty()
{
	CurrentDifficultyMultiplier += DifficultyScaleRate;

	for (TActorIterator<AEnemyCharacter> It(GetWorld()); It; ++It)
	{
		It->ApplyDifficultyMultiplier(CurrentDifficultyMultiplier);
	}
}

void AShooterGameMode::TickGameClock()
{
	if (!bGameOver)
	{
		ElapsedGameTime += 1.0f;
		OnTimerUpdated.Broadcast(ElapsedGameTime);
	}
}

void AShooterGameMode::SpawnEnemyWave()
{
	if (bGameOver || !EnemyClass) return;

	if (CurrentEnemyCount >= MaxEnemiesAlive) return;

	TArray<AActor*> SpawnPoints = GetSpawnPoints();
	if (SpawnPoints.Num() == 0) return;

	int32 EnemiesPerWave = FMath::Clamp(FMath::RoundToInt(CurrentDifficultyMultiplier), 1, 3);

	for (int32 i = 0; i < EnemiesPerWave && CurrentEnemyCount < MaxEnemiesAlive; ++i)
	{
		AActor* SpawnPoint = SpawnPoints[FMath::RandRange(0, SpawnPoints.Num() - 1)];
		FVector SpawnLocation = SpawnPoint->GetActorLocation();
		FRotator SpawnRotation = SpawnPoint->GetActorRotation();

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AEnemyCharacter* Enemy = GetWorld()->SpawnActor<AEnemyCharacter>(
			EnemyClass, SpawnLocation, SpawnRotation, SpawnParams);

		if (Enemy)
		{
			Enemy->ApplyDifficultyMultiplier(CurrentDifficultyMultiplier);
			CurrentEnemyCount++;
		}
	}
}

TArray<AActor*> AShooterGameMode::GetSpawnPoints() const
{
	TArray<AActor*> SpawnPoints;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("EnemySpawnPoint"), SpawnPoints);
	return SpawnPoints;
}
