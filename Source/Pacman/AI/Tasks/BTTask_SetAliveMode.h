#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_SetAliveMode.generated.h"

UCLASS()
class PACMAN_API UBTTask_SetAliveMode : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_SetAliveMode();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};