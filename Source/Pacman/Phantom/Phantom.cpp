#include "Phantom.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/StaticMeshComponent.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

APhantom::APhantom()
{
    PrimaryActorTick.bCanEverTick = true;

    // Initialisation explicite de l'état
    CurrentState = EPhantomState::Chasse;

    BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
    BodyMesh->SetupAttachment(RootComponent);
    BodyMesh->SetCollisionProfileName(TEXT("NoCollision"));
    BodyMesh->SetAbsolute(false, true, false);

    GetCharacterMovement()->bConstrainToPlane = true;
    GetCharacterMovement()->SetPlaneConstraintNormal(FVector(0.0f, 0.0f, 1.0f));
    GetCharacterMovement()->bOrientRotationToMovement = false;
    GetCharacterMovement()->bUseControllerDesiredRotation = false;
    GetCharacterMovement()->RotationRate = FRotator::ZeroRotator;

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;
}

void APhantom::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    if (BodyMesh && NormalMesh)
    {
        BodyMesh->SetStaticMesh(NormalMesh);
    }
}

void APhantom::BeginPlay()
{
    Super::BeginPlay();
    if (!NormalMaterial && BodyMesh)
    {
        NormalMaterial = BodyMesh->GetMaterial(BodyMaterialIndex);
    }
    SpawnLocation = GetActorLocation();

    //on cherche blinky pour inky
    if (PhantomType == EPhantomType::Inky_Bleu)
    {
        TArray<AActor*> AllGhosts;
        UGameplayStatics::GetAllActorsOfClass(GetWorld(), APhantom::StaticClass(), AllGhosts);
        for (AActor* Actor : AllGhosts)
        {
            if (APhantom* Ghost = Cast<APhantom>(Actor))
            {
                if (Ghost->PhantomType == EPhantomType::Blinky_Rouge)
                {
                    CachedBlinky = Ghost;
                    break;
                }
            }
        }
    }

    SetPhantomState(CurrentState);
}

void APhantom::SetPhantomState(EPhantomState NewState)
{
    CurrentState = NewState;

    switch (CurrentState)
    {
    case EPhantomState::Fuite:
        GetCharacterMovement()->MaxWalkSpeed = FuiteSpeed;
        BodyMesh->SetVisibility(true);
        if (FuiteMaterial)
        {
            BodyMesh->SetMaterial(BodyMaterialIndex, FuiteMaterial);
        }
        break;

    case EPhantomState::Mort:
        GetCharacterMovement()->MaxWalkSpeed = EatenSpeed;
        BodyMesh->SetVisibility(true);
        if (InvisibleMaterial)
        {
            BodyMesh->SetMaterial(BodyMaterialIndex, InvisibleMaterial);
        }
        break;

    default:
        GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
        BodyMesh->SetVisibility(true);
        if (NormalMaterial)
        {
            BodyMesh->SetMaterial(BodyMaterialIndex, NormalMaterial);
        }
        else
        {
            BodyMesh->EmptyOverrideMaterials();
        }
        break;
    }

    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        if (UBlackboardComponent* BB = AI->GetBlackboardComponent())
        {
            BB->SetValueAsEnum(FName("EtatCourant"), static_cast<uint8>(CurrentState));
        }
    }
}

FVector APhantom::GetChaseTarget(AActor* PacmanActor)
{
    if (!PacmanActor) return GetActorLocation();
    const FVector PacmanLoc = PacmanActor->GetActorLocation();
    
    // Utilise la direction RÉELLE de déplacement de Pac-Man plutôt que son ForwardVector décalé
    FVector PacmanDir = PacmanActor->GetVelocity().GetSafeNormal2D();
    if (PacmanDir.IsNearlyZero())
    {
        PacmanDir = PacmanActor->GetActorForwardVector();
    }

    FVector CalculatedTarget = PacmanLoc;
    switch (PhantomType)
    {
    case EPhantomType::Pinky_Rose:
        {
            const float DistToPacman = FVector::Dist2D(GetActorLocation(), PacmanLoc);
            const bool bIsPacmanStationary = PacmanActor->GetVelocity().Size() < 10.0f;
            if (DistToPacman < (TailleCase * 4.0f) || bIsPacmanStationary)
            {
                CalculatedTarget = PacmanLoc;
            }
            else
            {
                CalculatedTarget = PacmanLoc + (PacmanDir * (TailleCase * 4.0f));
            }
        }
        break;

    case EPhantomType::Inky_Bleu:
        {
            const float DistToPacman = FVector::Dist2D(GetActorLocation(), PacmanLoc);
            if (DistToPacman < (TailleCase * 3.0f))
            {
                CalculatedTarget = PacmanLoc;
            }
            else
            {
                const FVector PivotPoint = PacmanLoc + (PacmanDir * (TailleCase * 2.0f));
                const FVector BlinkyLoc = (CachedBlinky && CachedBlinky->CurrentState != EPhantomState::Mort) ? CachedBlinky->GetActorLocation() : GetActorLocation();
                CalculatedTarget = PivotPoint + (PivotPoint - BlinkyLoc);
            }
        }
        break;

    case EPhantomType::Clyde_Orange:
        {
            const float DistToPacman = FVector::Dist2D(GetActorLocation(), PacmanLoc);
            if (DistToPacman > (TailleCase * 8.0f))
            {
                CalculatedTarget = PacmanLoc;
            }
            else
            {
                const float DistToCorner = FVector::Dist2D(GetActorLocation(), DispersionCorner);
                if (DistToCorner <= 200.0f)
                {
                    if (UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld()))
                    {
                        FNavLocation PatrolPoint;
                        if (NavSys->GetRandomReachablePointInRadius(DispersionCorner, 200.0f, PatrolPoint))
                        {
                            return PatrolPoint.Location;
                        }
                    }
                }
                CalculatedTarget = DispersionCorner;
            }
        }
        break;

    case EPhantomType::Blinky_Rouge:
    default:
        CalculatedTarget = PacmanLoc;
        break;
    }

    return ProjectTargetToNavMesh(CalculatedTarget, PacmanLoc);
}

FVector APhantom::ProjectTargetToNavMesh(const FVector& TargetPoint, const FVector& FallbackPoint)
{
    if (UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld()))
    {
        FNavLocation ProjectedLocation;
        // Étendue réduite à 120 unités (2 cases) : s'il est dans un mur, il cherche dans LE couloir immédiat, pas à 15 mètres
        if (NavSys->ProjectPointToNavigation(TargetPoint, ProjectedLocation, FVector(120.0f, 120.0f, 100.0f)))
        {
            return ProjectedLocation.Location;
        }
    }
    // Si la cible calculée est inaccessible (hors map/dans un gros bloc), viser directement Pac-Man en fallback
    return FallbackPoint;
}

void APhantom::ResetPhantom()
{
    if (GetCharacterMovement())
    {
        GetCharacterMovement()->StopMovementImmediately();
    }
    
    SetActorLocation(SpawnLocation);
    SetPhantomState(EPhantomState::Chasse);
    
    if (AAIController* AI = Cast<AAIController>(GetController()))
    {
        AI->StopMovement();
        if (UBlackboardComponent* BB = AI->GetBlackboardComponent())
        {
            BB->SetValueAsVector(FName("TargetLocation"), SpawnLocation);
        }
    }
}