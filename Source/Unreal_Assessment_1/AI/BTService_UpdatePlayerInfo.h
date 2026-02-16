#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "BTService_UpdatePlayerInfo.generated.h"

UCLASS(Blueprintable, BlueprintType)
class UNREAL_ASSESSMENT_1_API UBTService_UpdatePlayerInfo : public UBTService
{
	GENERATED_BODY()

public:
	UBTService_UpdatePlayerInfo();

	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
		float DeltaSeconds) override;

protected:
	UPROPERTY(EditAnywhere, Category = "AI")
	FBlackboardKeySelector DistanceToPlayerKey;

	UPROPERTY(EditAnywhere, Category = "AI")
	FBlackboardKeySelector IsInAttackRangeKey;

	UPROPERTY(EditAnywhere, Category = "AI")
	float AttackRange = 1500.0f;
};
