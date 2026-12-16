#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Phantom.generated.h"

class UStaticMeshComponent;
class UMaterialInterface;

UENUM(BlueprintType)
enum class EPhantomState : uint8
{
	Chasse,
	Fuite,
	Dispertion,
	Mort
};

UENUM(BlueprintType)
enum class EPhantomType : uint8
{
	Blinky_Rouge,
	Pinky_Rose,
	Inky_Bleu,
	Clyde_Orange
};

UCLASS()
class PACMAN_API APhantom : public ACharacter
{
	GENERATED_BODY()

public:
	APhantom();
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	// Valeur par défaut obligatoirement définie sur Chasse
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pacman|State")
	EPhantomState CurrentState = EPhantomState::Chasse;

	UFUNCTION(BlueprintCallable, Category = "Pacman|Logic")
	void SetPhantomState(EPhantomState NewState);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pacman|Movement")
	float NormalSpeed = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pacman|Movement")
	float FuiteSpeed = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pacman|Movement")
	float EatenSpeed = 700.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pacman|Visual")
	UStaticMeshComponent* BodyMesh;

	UPROPERTY(EditDefaultsOnly, Category = "Pacman|Visual")
	UMaterialInterface* InvisibleMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Pacman|Visual")
	UMaterialInterface* FuiteMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Pacman|Visual")
	UMaterialInterface* NormalMaterial;

	UPROPERTY(EditDefaultsOnly, Category = "Pacman|Visual")
	UStaticMesh* NormalMesh = nullptr;
	
	UPROPERTY(EditDefaultsOnly, Category = "Pacman|Visual")
	int32 BodyMaterialIndex = 2;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pacman|AI")
	FVector DispersionCorner;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pacman|AI")
	float TailleCase = 60.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pacman|AI")
	EPhantomType PhantomType = EPhantomType::Blinky_Rouge;
	
	UFUNCTION(BlueprintCallable, Category = "Pacman|Logic")
	void ResetPhantom();
	
	FVector SpawnLocation;
	//si pacman regarde en dehors du navmesh (pour les algo des phantomes)
	FVector ProjectTargetToNavMesh(const FVector& TargetPoint, const FVector& FallbackPoint);
	
	UFUNCTION(BlueprintCallable, Category = "Pacman|AI")
	virtual FVector GetChaseTarget(AActor* PacmanActor);

	//récup bliky pour éco des perfs
	UPROPERTY(Transient)
	APhantom* CachedBlinky = nullptr;
};