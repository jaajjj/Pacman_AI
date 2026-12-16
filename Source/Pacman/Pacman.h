#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Pacman.generated.h"

class USphereComponent;
class USkeletalMeshComponent;
class UFloatingPawnMovement;
class UAudioComponent;
class USoundBase;

UCLASS()
class PACMAN_API APacman : public APawn
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:	
	APacman();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	void BougerHaut(float AxisValue);
	void BougerDroite(float AxisValue);
	
	void Die();
	void Respawn();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Pacman|Animation")
	void PlayDeathAnimation();

	UFUNCTION(BlueprintCallable, Category = "Pacman|Animation")
	void OnDeathAnimationFinished();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);
	
	UPROPERTY(EditDefaultsOnly, Category = "Pacman|Audio")
	USoundBase* MoveSound;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pacman|Audio")
	UAudioComponent* MoveAudioComponent;

private:
	//hitbox
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision", meta = (AllowPrivateAccess = "true"))
	USphereComponent* SphereCollider;

	//anim
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* PacmanMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	UFloatingPawnMovement* MovementComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (AllowPrivateAccess = "true"))
	float OriginOrientation = -67.0f;
	
	FVector CurrentVelocity;
	FVector SpawnLocation;
	FVector DefaultMeshScale;
	bool bIsDead = false;
};