#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindDispertionPoint.generated.h"

UCLASS()
class PACMAN_API UBTTask_FindDispertionPoint : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_FindDispertionPoint();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};