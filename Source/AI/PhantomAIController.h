#pragma once

class DEMO_API PhantomAIController : public PhantomAIController
{
    GENERATED_BODY()

public:

    PhantomAIController(const FObjectInitializer& ObjectInitializer);

    virtual void OnPossess(APawn* InPawn) override;

    UPROPERTY(Transient)
    class UBehaviorTreeComponent* BehaviorTreeComponent;

    UPROPERTY(Transient)
    class UBlackboardComponent* MyBlackboard;
};

