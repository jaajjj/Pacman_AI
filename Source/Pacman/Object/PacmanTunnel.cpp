#include "PacmanTunnel.h"
#include "Components/BoxComponent.h"
#include "Pacman/Pacman.h"

APacmanTunnel::APacmanTunnel()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = TriggerBox;
	TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
	TriggerBox->SetBoxExtent(FVector(40.0f, 40.0f, 60.0f));
}

void APacmanTunnel::BeginPlay()
{
	Super::BeginPlay();
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &APacmanTunnel::OnOverlapBegin);
}

void APacmanTunnel::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
								   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
								   bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this) return;

	if (OtherActor->IsA<APacman>())
	{
		// Téléporte directement aux coordonnées configurées
		OtherActor->SetActorLocation(TargetCoordinates);
	}
}