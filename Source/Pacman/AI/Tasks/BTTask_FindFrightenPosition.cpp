#include "BTTask_FindFrightenPosition.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"
#include "AIController.h"

EBTNodeResult::Type UBTTask_FindFrightenPosition::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	AAIController* AI = OwnerComp.GetAIOwner();
	if (!BB || !AI || !AI->GetPawn()) return EBTNodeResult::Failed;

	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSys) return EBTNodeResult::Failed;

	FNavLocation RandomPoint;
	//cherhce un point random
	if (NavSys->GetRandomReachablePointInRadius(AI->GetPawn()->GetActorLocation(), 1200.0f, RandomPoint))
	{
		BB->SetValueAsVector(FName("TargetLocation"), RandomPoint.Location);
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}