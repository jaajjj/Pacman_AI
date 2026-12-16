#include "BTTask_FindRespawnPoint.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_FindRespawnPoint::UBTTask_FindRespawnPoint()
{
	NodeName = "Find Respawn Point";
}

EBTNodeResult::Type UBTTask_FindRespawnPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB)
	{
		return EBTNodeResult::Failed;
	}

	//récup le loc du home
	const FVector HomeLocation = BB->GetValueAsVector(FName("HomeLoc"));
	BB->SetValueAsVector(FName("TargetLocation"), HomeLocation);

	return EBTNodeResult::Succeeded;
}