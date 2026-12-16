#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Phantom_IAController.generated.h"

class UBehaviorTreeComponent;
class UBlackboardComponent;
class UBehaviorTree;

UCLASS()
class PACMAN_API APhantom_IAController : public AAIController
{
	GENERATED_BODY()

public:
	APhantom_IAController();
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	UPROPERTY(Transient)
	UBehaviorTreeComponent* BehaviorTreeComponent;

	UPROPERTY(Transient)
	UBlackboardComponent* MyBlackboard;

	/** Référence vers l'asset Behavior Tree du fantôme (assignable dans l'éditeur) */
	UPROPERTY(EditDefaultsOnly, Category = "AI")
	UBehaviorTree* BehaviorTreeAsset;
};