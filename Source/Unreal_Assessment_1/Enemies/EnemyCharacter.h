#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

class AProjectile;

UCLASS()
class UNREAL_ASSESSMENT_1_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemyCharacter();
	
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ShootAtPlayer();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void Die();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void ApplyDifficultyMultiplier(float Multiplier);

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "AI")
	TArray<AActor*> PatrolPoints;
	
	UPROPERTY(BlueprintReadOnly, Category = "AI")
	int32 CurrentPatrolIndex = 0;
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	USceneComponent* MuzzlePoint;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	float AttackDamage = 10.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	float AttackRange = 1500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
	float AttackCooldown = 2.0f;
	
	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	bool bIsDead = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float BaseMoveSpeed = 400.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float MaxHealth = 60.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float CurrentHealth;
	
	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	USoundBase* DeathSound;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	USoundBase* ShootSound;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	UAnimMontage* ShootMontage;

	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<AProjectile> EnemyProjectileClass;

	bool bCanAttack = true;
	FTimerHandle AttackCooldownHandle;
	void ResetAttackCooldown();
};
