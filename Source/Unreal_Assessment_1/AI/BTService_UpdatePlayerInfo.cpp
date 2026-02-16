#include "BTService_UpdatePlayerInfo.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

UBTService_UpdatePlayerInfo::UBTService_UpdatePlayerInfo()
{
	NodeName = TEXT("Update Distance Info");
	Interval = 0.25f;
	RandomDeviation = 0.05f;
}

void UBTService_UpdatePlayerInfo::TickNode(UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return;

	APawn* AIPawn = AIController->GetPawn();
	if (!AIPawn) return;

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(AIPawn, 0);
	if (!PlayerPawn) return;

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return;

	float Distance = FVector::Dist(AIPawn->GetActorLocation(), PlayerPawn->GetActorLocation());
	BB->SetValueAsFloat(DistanceToPlayerKey.SelectedKeyName, Distance);

	bool bInAttackRange = Distance <= AttackRange;
	BB->SetValueAsBool(IsInAttackRangeKey.SelectedKeyName, bInAttackRange);
}
