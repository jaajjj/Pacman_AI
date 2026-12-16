#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_FindRespawnPoint.generated.h"

UCLASS()
class PACMAN_API UBTTask_FindRespawnPoint : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_FindRespawnPoint();

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};