#pragma once

#include "CoreMinimal.h"
#include "ACollectible.h"
#include "ACollectible.h"
#include "Fruit.generated.h"

USTRUCT(BlueprintType)
struct FFruitType
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* Mesh = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Score = 100;
};

UCLASS()
class PACMAN_API AFruit : public ACollectible
{
	GENERATED_BODY()

public:
	AFruit();

protected:
	virtual void BeginPlay() override;
	virtual void OnCollected(APawn* Collector) override;

	UPROPERTY(EditDefaultsOnly, Category = "Fruit Config")
	TArray<FFruitType> FruitVariations;

	UPROPERTY(EditDefaultsOnly, Category = "Fruit Config")
	float Lifespan = 10.0f;

	FTimerHandle DestroyTimerHandle;
};