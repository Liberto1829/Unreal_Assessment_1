#include "BTTask_ShootAtPlayer.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Unreal_Assessment_1/Enemies/EnemyCharacter.h"

UBTTask_ShootAtPlayer::UBTTask_ShootAtPlayer()
{
	NodeName = TEXT("Shoot At Player");
}

EBTNodeResult::Type UBTTask_ShootAtPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp,
	uint8* NodeMemory)
{
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return EBTNodeResult::Failed;

	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(AIController->GetPawn());
	if (!Enemy) return EBTNodeResult::Failed;

	// Face the target before shooting
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (BB)
	{
		AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(TargetActorKey.SelectedKeyName));
		if (TargetActor)
		{
			FVector Direction = (TargetActor->GetActorLocation() - Enemy->GetActorLocation()).GetSafeNormal();
			FRotator LookAtRotation = Direction.Rotation();
			Enemy->SetActorRotation(FRotator(0.0f, LookAtRotation.Yaw, 0.0f));
		}
	}

	Enemy->ShootAtPlayer();

	return EBTNodeResult::Succeeded;
}
