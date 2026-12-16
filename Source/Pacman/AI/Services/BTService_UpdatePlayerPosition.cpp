#include "BTService_UpdatePlayerPosition.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "AIController.h"
#include "Pacman/Phantom/Phantom.h"

UBTService_UpdatePlayerPosition::UBTService_UpdatePlayerPosition()
{
	NodeName = "Update Player Position";
	
	//actualisat°
	Interval = 0.5f;
	RandomDeviation = 0.1f;
}

void UBTService_UpdatePlayerPosition::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	AAIController* AI = OwnerComp.GetAIOwner();
	if (!BB || !AI) return;

	APhantom* Ghost = Cast<APhantom>(AI->GetPawn());
	AActor* Pacman = Cast<AActor>(BB->GetValueAsObject(FName("PacmanCible")));
	if (!Ghost || !Pacman) return;

	//update la position cherché selon le phantom
	const FVector TargetPoint = Ghost->GetChaseTarget(Pacman);
	BB->SetValueAsVector(FName("TargetLocation"), TargetPoint);
}