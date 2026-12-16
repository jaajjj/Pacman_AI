#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ACollectible.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class PACMAN_API ACollectible : public AActor
{
	GENERATED_BODY()
    
public: 
	ACollectible();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* SphereCollider;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Collectible")
	int32 ScoreValue = 10;

	/** Indique si cet objet compte pour vider le plateau (faux pour les fruits) */
	UPROPERTY(EditDefaultsOnly, Category = "Collectible")
	bool bCountsTowardsLevelClear = true;

	virtual void ResetCollectible();

protected:
	virtual void BeginPlay() override;

	virtual void OnCollected(APawn* Collector);

	UFUNCTION()
	virtual void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
								UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
								bool bFromSweep, const FHitResult& SweepResult);
};