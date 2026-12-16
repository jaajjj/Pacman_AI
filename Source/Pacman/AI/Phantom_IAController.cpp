#include "Phantom_IAController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Kismet/GameplayStatics.h"
#include "Pacman/Phantom/Phantom.h"

APhantom_IAController::APhantom_IAController()
{
	BehaviorTreeComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("BehaviorTreeComponent"));
}

void APhantom_IAController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (BehaviorTreeAsset)
	{
		RunBehaviorTree(BehaviorTreeAsset);
	}

	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		// 1. Définir Pacman
		if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
		{
			BB->SetValueAsObject(FName("PacmanCible"), PlayerPawn);
		}

		// 2. Définir les positions et l'état
		if (APhantom* Ghost = Cast<APhantom>(InPawn))
		{
			BB->SetValueAsVector(FName("HomeLoc"), Ghost->GetActorLocation());
			BB->SetValueAsVector(FName("DisperLoc"), Ghost->DispersionCorner);
			BB->SetValueAsEnum(FName("EtatCourant"), static_cast<uint8>(Ghost->CurrentState));
		}
	}
}

void APhantom_IAController::BeginPlay()
{
	Super::BeginPlay();

	// Sécurité si Pacman est apparu après OnPossess
	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		if (!BB->GetValueAsObject(FName("PacmanCible")))
		{
			if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
			{
				BB->SetValueAsObject(FName("PacmanCible"), PlayerPawn);
			}
		}
	}
}