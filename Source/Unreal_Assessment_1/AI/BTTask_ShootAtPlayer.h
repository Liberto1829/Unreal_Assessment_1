#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BehaviorTree/BehaviorTreeTypes.h"
#include "BTTask_ShootAtPlayer.generated.h"

UCLASS(Blueprintable, BlueprintType)
class UNREAL_ASSESSMENT_1_API UBTTask_ShootAtPlayer : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_ShootAtPlayer();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp,
		uint8* NodeMemory) override;

	UPROPERTY(EditAnywhere, Category = "AI")
	FBlackboardKeySelector TargetActorKey;
};
