#include "BTTask_FindDispertionPoint.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"
#include "AIController.h"

UBTTask_FindDispertionPoint::UBTTask_FindDispertionPoint()
{
	NodeName = "Find Scatter Point";
}

EBTNodeResult::Type UBTTask_FindDispertionPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	AAIController* AI = OwnerComp.GetAIOwner();
	if (!BB || !AI || !AI->GetPawn()) return EBTNodeResult::Failed;

	const FVector GhostLoc = AI->GetPawn()->GetActorLocation();
	const FVector DisperLoc = BB->GetValueAsVector(FName("DisperLoc"));

	//si loin du coin, on y va
	if (FVector::Dist2D(GhostLoc, DisperLoc) > 300.0f)
	{
		BB->SetValueAsVector(FName("TargetLocation"), DisperLoc);
		return EBTNodeResult::Succeeded;
	}

	//si il est pas loin, on se déplace proche
	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (!NavSys) return EBTNodeResult::Failed;	

	FNavLocation RandomPoint;
	if (NavSys->GetRandomReachablePointInRadius(DisperLoc, 300.0f, RandomPoint))
	{
		BB->SetValueAsVector(FName("TargetLocation"), RandomPoint.Location);
		return EBTNodeResult::Succeeded;
	}

	return EBTNodeResult::Failed;
}