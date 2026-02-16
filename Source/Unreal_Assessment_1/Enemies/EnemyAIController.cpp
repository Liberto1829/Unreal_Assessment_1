#include "EnemyAIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

const FName AEnemyAIController::BB_TargetActor = FName("TargetActor");
const FName AEnemyAIController::BB_PatrolLocation = FName("PatrolLocation");
const FName AEnemyAIController::BB_CanSeePlayer = FName("CanSeePlayer");
const FName AEnemyAIController::BB_DistanceToPlayer = FName("DistanceToPlayer");
const FName AEnemyAIController::BB_IsInAttackRange = FName("IsInAttackRange");
const FName AEnemyAIController::BB_LastKnownLocation = FName("LastKnownLocation");

AEnemyAIController::AEnemyAIController()
{
	BehaviorTreeAsset = nullptr;
	BlackboardAsset = nullptr;

	SetGenericTeamId(FGenericTeamId(1));

	PerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComp"));
	SetPerceptionComponent(*PerceptionComp);
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (BehaviorTreeAsset && BlackboardAsset)
	{
		UBlackboardComponent* BlackboardComp = nullptr;
		UseBlackboard(BlackboardAsset, BlackboardComp);
		RunBehaviorTree(BehaviorTreeAsset);
	}
	
	PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyAIController::OnTargetPerceptionUpdated);
}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB) return;

	if (Stimulus.WasSuccessfullySensed())
	{
		BB->SetValueAsObject(BB_TargetActor, Actor);
		BB->SetValueAsBool(BB_CanSeePlayer, true);
	}
	else
	{
		BB->ClearValue(BB_TargetActor);
		BB->SetValueAsBool(BB_CanSeePlayer, false);
		BB->SetValueAsVector(BB_LastKnownLocation, Stimulus.StimulusLocation);
	}
}
