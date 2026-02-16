#include "BTTask_FindPatrolPoint.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Unreal_Assessment_1/Enemies/EnemyCharacter.h"

UBTTask_FindPatrolPoint::UBTTask_FindPatrolPoint()
{
	NodeName = TEXT("Find Patrol Point");
}

EBTNodeResult::Type UBTTask_FindPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;

	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(AIController->GetPawn());
	if (!Enemy) return EBTNodeResult::Failed;

	if (Enemy->PatrolPoints.Num() == 0) return EBTNodeResult::Failed;

	// Get current patrol point
	AActor* PatrolPoint = Enemy->PatrolPoints[Enemy->CurrentPatrolIndex];
	if (!PatrolPoint) return EBTNodeResult::Failed;

	// Set location on blackboard
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return EBTNodeResult::Failed;

	BB->SetValueAsVector(PatrolLocationKey.SelectedKeyName, PatrolPoint->GetActorLocation());

	// Advance to next patrol point (cycle)
	Enemy->CurrentPatrolIndex = (Enemy->CurrentPatrolIndex + 1) % Enemy->PatrolPoints.Num();

	return EBTNodeResult::Succeeded;
}
