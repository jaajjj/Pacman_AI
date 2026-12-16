#include "Pacman.h"
#include "Components/SphereComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Logic/PacmanGameModeBase.h"
#include "Modules/ModuleManager.h"
#include "Phantom/Phantom.h"
#include "Components/AudioComponent.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Pacman, "Pacman");

APacman::APacman()
{
    PrimaryActorTick.bCanEverTick = true;
    
    SphereCollider = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollider"));
    RootComponent = SphereCollider;
    
    SphereCollider->InitSphereRadius(45.0f); 
    SphereCollider->SetCollisionProfileName(TEXT("Pawn")); 
    
    SphereCollider->SetGenerateOverlapEvents(true);
    SphereCollider->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
    SphereCollider->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    
    //lock pos/rot
    SphereCollider->BodyInstance.bLockZTranslation = true;
    SphereCollider->BodyInstance.bLockXRotation = true;
    SphereCollider->BodyInstance.bLockYRotation = true;
    
    PacmanMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("PacmanMesh"));
    PacmanMesh->SetupAttachment(RootComponent);
    
    PacmanMesh->SetCollisionProfileName(TEXT("NoCollision")); 
    
    MoveAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("MoveAudioComponent"));
    MoveAudioComponent->SetupAttachment(RootComponent);
    MoveAudioComponent->bAutoActivate = false;
    
    MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
    MovementComponent->MaxSpeed = 600.0f;
}

void APacman::BeginPlay()
{
    Super::BeginPlay();
    SpawnLocation = GetActorLocation();
    if (PacmanMesh)
    {
        DefaultMeshScale = PacmanMesh->GetRelativeScale3D();
    }
    SphereCollider->OnComponentBeginOverlap.AddDynamic(this, &APacman::OnOverlapBegin);
    if (MoveAudioComponent && MoveSound)
    {
        MoveAudioComponent->SetSound(MoveSound);
        MoveAudioComponent->Play();
    }
}

void APacman::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
                             UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
                             bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor || OtherActor == this || bIsDead) return;

    if (APhantom* Ghost = Cast<APhantom>(OtherActor))
    {
        APacmanGameModeBase* GM = Cast<APacmanGameModeBase>(GetWorld()->GetAuthGameMode());

        //fantome mort
        if (Ghost->CurrentState == EPhantomState::Mort)
        {
            return;
        }

        //fantome effrayé
        if (Ghost->CurrentState == EPhantomState::Fuite)
        {
            Ghost->SetPhantomState(EPhantomState::Mort);
            if (GM)
            {
                GM->OnPhantomEaten();
            }
            return;
        }

        //fantome normal
        if (Ghost->CurrentState == EPhantomState::Chasse || Ghost->CurrentState == EPhantomState::Dispertion)
        {
            Die();
        }
    }
}
void APacman::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
    if (!CurrentVelocity.IsNearlyZero())
    {
        //bouge
        MovementComponent->AddInputVector(CurrentVelocity);

        //orientation
        float TargetYaw = CurrentVelocity.ToOrientationRotator().Yaw - 90.0f;
        FRotator TargetRot = FRotator(0.0f, TargetYaw, OriginOrientation);
        FRotator SmoothRot = FMath::RInterpConstantTo(GetActorRotation(), TargetRot, DeltaTime, 720.0f);

        SetActorRotation(SmoothRot);
    }
    const float LimiteDroite = 750.0f; 
    const float LimiteGauche = -750.0f;

    FVector CurrentPos = GetActorLocation();

    //tp a gauche
    if (CurrentPos.X > LimiteDroite)
    {
        CurrentPos.X = LimiteGauche + 40.0f;
        SetActorLocation(CurrentPos, false, nullptr, ETeleportType::ResetPhysics);
    }
    //tp à droite
    else if (CurrentPos.X < LimiteGauche)
    {
        CurrentPos.X = LimiteDroite - 40.0f;
        SetActorLocation(CurrentPos, false, nullptr, ETeleportType::ResetPhysics);
    }

    // Lock Z = 60
    if (!FMath::IsNearlyEqual(GetActorLocation().Z, 60.0f, 0.1f))
    {
        FVector FixedLocation = GetActorLocation();
        FixedLocation.Z = 60.0f;
        SetActorLocation(FixedLocation);
    }
}

void APacman::Die()
{
    if (bIsDead) return;
    bIsDead = true;
    
    if (MoveAudioComponent)
    {
        MoveAudioComponent->Stop();
    }
    
    CurrentVelocity = FVector::ZeroVector;
    if (MovementComponent)
    {
        MovementComponent->StopActiveMovement();
    }

    //coupe collisions et contrôles
    if (SphereCollider)
    {
        SphereCollider->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    }
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        DisableInput(PC);
    }
    
    PlayDeathAnimation();
}

void APacman::OnDeathAnimationFinished()
{
    if (APacmanGameModeBase* GM = Cast<APacmanGameModeBase>(GetWorld()->GetAuthGameMode()))
    {
        GM->LoseHp();
    }
}

void APacman::Respawn()
{
    if (MoveAudioComponent)
    {
        MoveAudioComponent->Play();
    }
    bIsDead = false;
    CurrentVelocity = FVector::ZeroVector;
    SetActorLocation(SpawnLocation);

    //remet la taille déf
    if (PacmanMesh)
    {
        PacmanMesh->SetRelativeScale3D(DefaultMeshScale);
    }

    //réactive collisions et contrôles
    if (SphereCollider)
    {
        SphereCollider->SetCollisionProfileName(TEXT("Pawn"));
        SphereCollider->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    }
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        EnableInput(PC);
    }
}

void APacman::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis("BougerHaut", this, &APacman::BougerHaut);
    PlayerInputComponent->BindAxis("BougerDroite", this, &APacman::BougerDroite);
}

void APacman::BougerHaut(float AxisValue)
{
    CurrentVelocity.Y = FMath::Clamp(AxisValue, -1.0f, 1.0f);
}

void APacman::BougerDroite(float AxisValue)
{
    CurrentVelocity.X = FMath::Clamp(AxisValue, -1.0f, 1.0f);
}