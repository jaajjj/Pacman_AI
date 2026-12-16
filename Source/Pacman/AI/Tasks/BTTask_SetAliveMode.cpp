#include "BTTask_SetAliveMode.h"
#include "AIController.h"
#include "Pacman/Phantom/Phantom.h"

UBTTask_SetAliveMode::UBTTask_SetAliveMode()
{
	NodeName = "Set Alive Mode";
}

EBTNodeResult::Type UBTTask_SetAliveMode::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AI = OwnerComp.GetAIOwner();
	if (!AI)
	{
		return EBTNodeResult::Failed;
	}

	APhantom* Ghost = Cast<APhantom>(AI->GetPawn());
	if (!Ghost)
	{
		return EBTNodeResult::Failed;
	}

	//mode normal pour le phantom
	Ghost->SetPhantomState(EPhantomState::Chasse);

	return EBTNodeResult::Succeeded;
}