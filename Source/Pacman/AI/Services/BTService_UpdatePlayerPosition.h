#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_UpdatePlayerPosition.generated.h"

UCLASS()
class PACMAN_API UBTService_UpdatePlayerPosition : public UBTService
{
	GENERATED_BODY()

public:
	UBTService_UpdatePlayerPosition();

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
};