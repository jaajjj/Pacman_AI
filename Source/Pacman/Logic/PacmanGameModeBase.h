#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PacmanGameModeBase.generated.h"

class ACollectible;
class AFruit;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHpChangedSignature, int32, NewHp);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameOverSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameWonSignature);

UCLASS()
class PACMAN_API APacmanGameModeBase : public AGameModeBase
{
    GENERATED_BODY()

public:
    APacmanGameModeBase();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    void RegisterPUps(ACollectible* PUps);
    void OnPUpsCollected(ACollectible* PUps);
    void ResetLevel();
    void OnPhantomEaten();

    UFUNCTION(BlueprintCallable, Category = "Pacman Game")
    void LoseHp();

    UFUNCTION(BlueprintPure, Category = "Pacman Game")
    int32 GetCurrentHp() const { return Hp; }

    // Dispatchers d'événements pour l'UI
    UPROPERTY(BlueprintAssignable, Category = "Pacman Events")
    FOnHpChangedSignature OnHpChanged;

    UPROPERTY(BlueprintAssignable, Category = "Pacman Events")
    FOnGameOverSignature OnGameOver;

    UPROPERTY(BlueprintAssignable, Category = "Pacman Events")
    FOnGameWonSignature OnGameWon;

    UFUNCTION(BlueprintCallable, Category = "Pacman|Game")
    void StartFrightenedMode();
    void EndFrightenedMode();
    
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Score")
    int32 CurrentScore = 0;
    
    //Sons
    UPROPERTY(EditDefaultsOnly, Category = "Pacman|Audio")
    USoundBase* GhostEatenSound;

    UPROPERTY(EditDefaultsOnly, Category = "Pacman|Audio")
    USoundBase* GameWonSound;

    UPROPERTY(EditDefaultsOnly, Category = "Pacman|Audio")
    USoundBase* GameOverSound;

    UPROPERTY(EditDefaultsOnly, Category = "Pacman|Audio")
    USoundBase* PowerUpEatSound;

    //Musiques
    UPROPERTY(EditDefaultsOnly, Category = "Pacman|Audio")
    USoundBase* Menu_Music;

    UPROPERTY(EditDefaultsOnly, Category = "Pacman|Audio")
    USoundBase* GameMusic;

    UFUNCTION(BlueprintCallable, Category = "Pacman|Audio")
    void PlayMenuMusic();

    UFUNCTION(BlueprintCallable, Category = "Pacman|Audio")
    void PlayGameMusic();

protected:

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rules")
    int32 TotalPUps = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rules")
    int32 PUpsEaten = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pacman|Rules")
    int32 MaxHp = 3;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pacman|Rules")
    int32 Hp;

    void GameOver();
    void GameWon();
    void StartSlowdown();
    void FreezeGame();
    void ResetRound();

    //endGame
    bool bIsSlowingDown = false;
    float SlowdownTimer = 0.0f;
    const float SlowdownDuration = 1.0f; // 1 seconde de transition

    UPROPERTY(EditDefaultsOnly, Category = "Fruit")
    int32 FruitSpawnCount = 70;

    UPROPERTY(EditDefaultsOnly, Category = "Fruit")
    TSubclassOf<AFruit> FruitClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fruit")
    FVector FruitSpawnLocation;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fruit")
    FRotator Rotation = FRotator::ZeroRotator;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fruit")
    FVector Scale = FVector(1.0f, 1.0f, 1.0f);
    //Phantom
    FTimerHandle FrightenedTimerHandle;
    FTimerHandle GhostModeTimerHandle;

    void SetGhostsToChase();
    void SetGhostsToDispertion();

    UPROPERTY(EditDefaultsOnly, Category = "Pacman|Timers")
    float ChaseDuration = 20.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Pacman|Timers")
    float ScatterDuration = 7.0f;
    
    UFUNCTION(BlueprintCallable, Category = "Pacman Game")
    void RestartGame();
    
    UPROPERTY(Transient)
    UAudioComponent* MusicAudioComponent;
    
    UPROPERTY(Transient)
    UAudioComponent* FrightenedAudioComponent;

private:
    UPROPERTY()
    TArray<ACollectible*> LevelPUps;

    void SpawnFruit();
};