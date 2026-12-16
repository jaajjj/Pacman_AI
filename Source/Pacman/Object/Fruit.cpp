#include "Fruit.h"
#include "Components/StaticMeshComponent.h"

AFruit::AFruit()
{
	bCountsTowardsLevelClear = false;
}

void AFruit::BeginPlay()
{
	Super::BeginPlay();

	if (FruitVariations.Num() > 0)
	{
		const int32 RandomIndex = FMath::RandRange(0, FruitVariations.Num() - 1);
		const FFruitType& Selected = FruitVariations[RandomIndex];

		ScoreValue = Selected.Score;
		if (Selected.Mesh)
		{
			MeshComponent->SetStaticMesh(Selected.Mesh);
		}
	}

	GetWorldTimerManager().SetTimer(DestroyTimerHandle, [this]()
	{
		Destroy();
	}, Lifespan, false);
}

void AFruit::OnCollected(APawn* Collector)
{
	Super::OnCollected(Collector);
	GetWorldTimerManager().ClearTimer(DestroyTimerHandle);
	Destroy();
}