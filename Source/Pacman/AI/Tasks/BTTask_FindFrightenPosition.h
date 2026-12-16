#pragma once
#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindFrightenPosition.generated.h"

UCLASS()
class PACMAN_API UBTTask_FindFrightenPosition : public UBTTaskNode
{
	GENERATED_BODY()
public:
	UBTTask_FindFrightenPosition() { NodeName = "Find Frighten Position"; }
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};