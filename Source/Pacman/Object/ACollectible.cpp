#include "ACollectible.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Pacman/Pacman.h"
#include "Pacman/Logic/PacmanGameModeBase.h"

ACollectible::ACollectible()
{
    PrimaryActorTick.bCanEverTick = false;

    SphereCollider = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollider"));
    RootComponent = SphereCollider;
    SphereCollider->InitSphereRadius(25.0f);
    SphereCollider->SetCollisionProfileName(TEXT("Trigger"));
    SphereCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    SphereCollider->SetCollisionResponseToAllChannels(ECR_Ignore);
    SphereCollider->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    SphereCollider->SetGenerateOverlapEvents(true);

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComponent->SetupAttachment(RootComponent);
    MeshComponent->SetCollisionProfileName(TEXT("NoCollision"));
}

void ACollectible::BeginPlay()
{
    Super::BeginPlay();

    SphereCollider->OnComponentBeginOverlap.AddDynamic(this, &ACollectible::OnOverlapBegin);

    if (APacmanGameModeBase* GM = Cast<APacmanGameModeBase>(GetWorld()->GetAuthGameMode()))
    {
        GM->RegisterPUps(this);
    }
    
}

void ACollectible::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                                  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                                  bool bFromSweep, const FHitResult& SweepResult)
{
    UE_LOG(LogTemp, Warning, TEXT("Overlap détecté avec : %s"), *GetNameSafe(OtherActor));
    if (OtherActor && OtherActor->IsA<APacman>())
    {
        OnCollected(Cast<APawn>(OtherActor));
    }
}

void ACollectible::OnCollected(APawn* Collector)
{
    //disparait après avoir été récup
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);

    if (APacmanGameModeBase* GM = Cast<APacmanGameModeBase>(GetWorld()->GetAuthGameMode()))
    {
        GM->OnPUpsCollected(this);
    }
}

void ACollectible::ResetCollectible()
{
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
}