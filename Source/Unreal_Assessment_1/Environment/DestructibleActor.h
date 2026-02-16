#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DestructibleActor.generated.h"

class UStaticMeshComponent;
class UBoxComponent;

UCLASS()
class UNREAL_ASSESSMENT_1_API ADestructibleActor : public AActor
{
	GENERATED_BODY()

public:
	ADestructibleActor();

	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
		AController* EventInstigator, AActor* DamageCauser) override;


protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
	UStaticMeshComponent* IntactMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stats")
	float MaxHealth = 50.f;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	float CurrentHealth;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	UStaticMesh* DebrisMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	int32 DebrisCount = 5;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	float DebrisImpulseStrength = 500.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	float DebrisLifespan = 5.f;

	UPROPERTY(EditDefaultsOnly, Category = "Destruction")
	FVector DebrisScale = FVector(0.3f);

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	USoundBase* DestructionSound;

	UPROPERTY(BlueprintReadOnly, Category = "Stats")
	bool bIsDestroyed = false;
	
	UFUNCTION(BlueprintCallable, Category = "Destruction")
	void DestroyObject();

	void SpawnDebris(const FVector& Origin);
};
