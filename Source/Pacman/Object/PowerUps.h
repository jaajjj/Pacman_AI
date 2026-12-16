#pragma once
#include "CoreMinimal.h"
#include "ACollectible.h"
#include "ACollectible.h"
#include "PowerUps.generated.h"

UCLASS()
class PACMAN_API APowerUps : public ACollectible
{
	GENERATED_BODY()
public:
	APowerUps();

protected:
	virtual void OnCollected(APawn* Collector) override;
};