#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PacmanTunnel.generated.h"

class UBoxComponent;

UCLASS()
class PACMAN_API APacmanTunnel : public AActor
{
	GENERATED_BODY()

public:
	APacmanTunnel();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tunnel")
	UBoxComponent* TriggerBox;

	// Coordonnées exactes où envoyer l'acteur
	UPROPERTY(EditInstanceOnly, Category = "Tunnel")
	FVector TargetCoordinates;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);
};