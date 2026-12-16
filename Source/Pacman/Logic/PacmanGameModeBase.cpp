#include "PacmanGameModeBase.h"
#include "../Object/ACollectible.h"
#include "../Object/Fruit.h"
#include "Kismet/GameplayStatics.h"
#include "Pacman/Pacman.h"
#include "Pacman/Phantom/Phantom.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Misc/App.h"
#include "Components/AudioComponent.h"

APacmanGameModeBase::APacmanGameModeBase()
{
    PrimaryActorTick.bCanEverTick = true;
    Hp = 3;
}

void APacmanGameModeBase::BeginPlay()
{
    Super::BeginPlay();
    
    FString CurrentLevel = UGameplayStatics::GetCurrentLevelName(this);
    if (CurrentLevel.Contains(TEXT("Menu"), ESearchCase::IgnoreCase))
    {
        PlayMenuMusic();
    }
    else
    {
        PlayGameMusic();
        SetGhostsToDispertion();
    }
    
    //Vitesse normal du jeu
    UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
    bIsSlowingDown = false;
    SlowdownTimer = 0.0f;
    Hp = MaxHp;
    OnHpChanged.Broadcast(Hp);
}

void APacmanGameModeBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsSlowingDown)
    {
        SlowdownTimer += FApp::GetDeltaTime();
        const float Progress = FMath::Clamp(SlowdownTimer / SlowdownDuration, 0.0f, 1.0f);

        //slow
        const float CurrentDilation = FMath::Lerp(1.0f, 0.0f, Progress);
        UGameplayStatics::SetGlobalTimeDilation(GetWorld(), CurrentDilation);

        if (Progress >= 1.0f)
        {
            bIsSlowingDown = false;
            FreezeGame();
        }
    }
}

void APacmanGameModeBase::RegisterPUps(ACollectible* PUps)
{
    if (PUps)
    {
        LevelPUps.Add(PUps);
        if (PUps->bCountsTowardsLevelClear)
        {
            TotalPUps++;
        }
    }
}

void APacmanGameModeBase::OnPUpsCollected(ACollectible* PUps)
{
    if (!PUps) return;

    CurrentScore += PUps->ScoreValue;

    if (PUps->bCountsTowardsLevelClear)
    {
        PUpsEaten++;
        if (PUpsEaten == FruitSpawnCount)
        {
            SpawnFruit();
        }
        //tout est mangé
        if (PUpsEaten >= TotalPUps)
        {
            GameWon();
        }
    }
}

void APacmanGameModeBase::OnPhantomEaten()
{
    CurrentScore += 100;
    if (GhostEatenSound)
    {
        UGameplayStatics::PlaySound2D(this, GhostEatenSound);
    }
}

void APacmanGameModeBase::SpawnFruit()
{
    if (!FruitClass) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    FTransform SpawnTransform(Rotation, FruitSpawnLocation, Scale);

    GetWorld()->SpawnActor<AFruit>(FruitClass, SpawnTransform, SpawnParams);
}

void APacmanGameModeBase::ResetLevel()
{
    PUpsEaten = 0;
    for (ACollectible* PUps : LevelPUps)
    {
        if (IsValid(PUps))
        {
            PUps->ResetCollectible();
        }
    }
}

void APacmanGameModeBase::RestartGame()
{
    PlayGameMusic();
    //reset var
    bIsSlowingDown = false;
    SlowdownTimer = 0.0f;
    UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
    CurrentScore = 0;
    ResetLevel();
    Hp = MaxHp;
    OnHpChanged.Broadcast(Hp);
    
    //Reset ohantom
    TArray<AActor*> FoundGhosts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APhantom::StaticClass(), FoundGhosts);
    for (AActor* GhostActor : FoundGhosts)
    {
        if (APhantom* Ghost = Cast<APhantom>(GhostActor))
        {
            if (Ghost->GetCharacterMovement())
            {
                Ghost->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
            }
            Ghost->ResetPhantom();
        }
    }
    GetWorldTimerManager().ClearTimer(GhostModeTimerHandle);
    GetWorldTimerManager().ClearTimer(FrightenedTimerHandle);
    SetGhostsToDispertion();
    
    //reset pcman
    if (APacman* PacmanPawn = Cast<APacman>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        PacmanPawn->Respawn();
        if (APlayerController* PC = Cast<APlayerController>(PacmanPawn->GetController()))
        {
            PacmanPawn->EnableInput(PC);
            PC->SetShowMouseCursor(false);
            
            FInputModeGameOnly InputMode;
            PC->SetInputMode(InputMode);
        }
    }
}

void APacmanGameModeBase::LoseHp()
{
    if (Hp <= 0) return;

    Hp--;
    OnHpChanged.Broadcast(Hp);

    if (Hp > 0)
    {
        ResetRound();
    }
    else
    {
        GameOver(); //Fin du jeu
    }
}

void APacmanGameModeBase::ResetRound()
{
    if (FrightenedAudioComponent)
    {
        FrightenedAudioComponent->Stop();
    }
    //reset phantom
    TArray<AActor*> FoundGhosts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APhantom::StaticClass(), FoundGhosts);
    for (AActor* GhostActor : FoundGhosts)
    {
        if (APhantom* Ghost = Cast<APhantom>(GhostActor))
        {
            Ghost->ResetPhantom();
        }
    }

    GetWorldTimerManager().ClearTimer(FrightenedTimerHandle);
    SetGhostsToDispertion();

    //respawn pacman
    if (APacman* PacmanPawn = Cast<APacman>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        PacmanPawn->Respawn();
    }
}

void APacmanGameModeBase::StartSlowdown()
{
    if (bIsSlowingDown) return;

    bIsSlowingDown = true;
    SlowdownTimer = 0.0f;
    
    GetWorldTimerManager().ClearTimer(GhostModeTimerHandle);
    GetWorldTimerManager().ClearTimer(FrightenedTimerHandle);

    if (FrightenedAudioComponent)
    {
        FrightenedAudioComponent->Stop();
    }
    
    if (APacman* PacmanPawn = Cast<APacman>(UGameplayStatics::GetPlayerPawn(this, 0)))
    {
        if (PacmanPawn->MoveAudioComponent)
        {
            PacmanPawn->MoveAudioComponent->Stop();
        }
    }
    
    //stop le mouvement
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
    {
        if (APawn* PlayerPawn = PC->GetPawn())
        {
            PlayerPawn->DisableInput(PC);
        }
        PC->SetShowMouseCursor(true);
    }
}

void APacmanGameModeBase::FreezeGame()
{
    UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.0f);

    //stope les mouvement des phantom
    TArray<AActor*> FoundGhosts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APhantom::StaticClass(), FoundGhosts);
    for (AActor* GhostActor : FoundGhosts)
    {
        if (APhantom* Ghost = Cast<APhantom>(GhostActor))
        {
            if (Ghost->GetCharacterMovement())
            {
                Ghost->GetCharacterMovement()->StopMovementImmediately();
                Ghost->GetCharacterMovement()->DisableMovement();
            }
        }
    }
}

void APacmanGameModeBase::GameOver()
{
    if (MusicAudioComponent)
    {
        MusicAudioComponent->Stop();
    }

    if (GameOverSound)
    {
        UGameplayStatics::PlaySound2D(this, GameOverSound);
    }
    StartSlowdown();
    OnGameOver.Broadcast();
}

void APacmanGameModeBase::GameWon()
{
    
    if (MusicAudioComponent)
    {
        MusicAudioComponent->Stop();
    }

    if (GameWonSound)
    {
        UGameplayStatics::PlaySound2D(this, GameWonSound);
    }
    StartSlowdown();
    OnGameWon.Broadcast();
}

void APacmanGameModeBase::StartFrightenedMode()
{
    if (FrightenedAudioComponent && FrightenedAudioComponent->IsPlaying())
    {
        FrightenedAudioComponent->Stop();
    }
    if (PowerUpEatSound)
    {
        FrightenedAudioComponent = UGameplayStatics::SpawnSound2D(this, PowerUpEatSound, 1.0f, 1.0f, 0.0f, nullptr, false, false);
    }
    
    TArray<AActor*> FoundGhosts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APhantom::StaticClass(), FoundGhosts);

    for (AActor* GhostActor : FoundGhosts)
    {
        if (APhantom* Ghost = Cast<APhantom>(GhostActor))
        {
            if (Ghost->CurrentState != EPhantomState::Mort)
            {
                Ghost->SetPhantomState(EPhantomState::Fuite);
            }
        }
    }

    GetWorldTimerManager().ClearTimer(FrightenedTimerHandle);
    GetWorldTimerManager().SetTimer(FrightenedTimerHandle, this, &APacmanGameModeBase::EndFrightenedMode, 10.0f, false);
}

void APacmanGameModeBase::EndFrightenedMode()
{
    if (FrightenedAudioComponent)
    {
        FrightenedAudioComponent->Stop();
    }
    TArray<AActor*> FoundGhosts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APhantom::StaticClass(), FoundGhosts);

    for (AActor* GhostActor : FoundGhosts)
    {
        if (APhantom* Ghost = Cast<APhantom>(GhostActor))
        {
            if (Ghost->CurrentState == EPhantomState::Fuite)
            {
                Ghost->SetPhantomState(EPhantomState::Chasse);
            }
        }
    }
}

void APacmanGameModeBase::SetGhostsToDispertion()
{
    TArray<AActor*> FoundGhosts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APhantom::StaticClass(), FoundGhosts);
    for (AActor* GhostActor : FoundGhosts)
    {
        if (APhantom* Ghost = Cast<APhantom>(GhostActor))
        {
            if (Ghost->CurrentState != EPhantomState::Fuite && Ghost->CurrentState != EPhantomState::Mort)
            {
                Ghost->SetPhantomState(EPhantomState::Dispertion);
            }
        }
    }

    GetWorldTimerManager().SetTimer(GhostModeTimerHandle, this, &APacmanGameModeBase::SetGhostsToChase, ScatterDuration, false);
}

void APacmanGameModeBase::SetGhostsToChase()
{
    TArray<AActor*> FoundGhosts;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APhantom::StaticClass(), FoundGhosts);
    for (AActor* GhostActor : FoundGhosts)
    {
        if (APhantom* Ghost = Cast<APhantom>(GhostActor))
        {
            if (Ghost->CurrentState != EPhantomState::Fuite && Ghost->CurrentState != EPhantomState::Mort)
            {
                Ghost->SetPhantomState(EPhantomState::Chasse);
            }
        }
    }

    GetWorldTimerManager().SetTimer(GhostModeTimerHandle, this, &APacmanGameModeBase::SetGhostsToDispertion, ChaseDuration, false);
}

//Music 
void APacmanGameModeBase::PlayGameMusic()
{
    if (MusicAudioComponent)
    {
        MusicAudioComponent->Stop();
    }

    if (GameMusic)
    {
        MusicAudioComponent = UGameplayStatics::SpawnSound2D(this, GameMusic, 1.0f, 1.0f, 0.0f, nullptr, false, false);
    }
}

void APacmanGameModeBase::PlayMenuMusic()
{
    if (MusicAudioComponent)
    {
        MusicAudioComponent->Stop();
    }

    if (Menu_Music)
    {
        MusicAudioComponent = UGameplayStatics::SpawnSound2D(this, Menu_Music, 1.0f, 1.0f, 0.0f, nullptr, false, false);
    }
}