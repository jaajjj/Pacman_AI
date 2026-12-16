#include "PowerUps.h"
#include "Pacman/Logic/PacmanGameModeBase.h"

APowerUps::APowerUps()
{
	ScoreValue = 50;
	bCountsTowardsLevelClear = false;
}

void APowerUps::OnCollected(APawn* Collector)
{
	Super::OnCollected(Collector);
	if (APacmanGameModeBase* GM = Cast<APacmanGameModeBase>(GetWorld()->GetAuthGameMode()))
	{
		GM->StartFrightenedMode();
	}
}
