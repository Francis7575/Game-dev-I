
#include "CoinCounter.h"
#include "Kismet/GameplayStatics.h"
#include "Coin.h"

UCoinCounter::UCoinCounter()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// Called when the game starts
void UCoinCounter::BeginPlay()
{
	Super::BeginPlay();

	// Find all coins currently placed in the level
	TArray<AActor*> Coins;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		ACoin::StaticClass(),
		Coins
	);

	// Store the total number of coins
	TotalCoins = Coins.Num();

	// Start with zero collected coins
	CollectedCoins = 0;

	// Notify the HUD of the initial values
	OnCoinCountChanged.Broadcast(CollectedCoins, TotalCoins);
}

// Called whenever the player collects a coin
void UCoinCounter::AddCoin()
{
	// Increase the collected coin count
	CollectedCoins++;

	// Notify the HUD of the updated values
	OnCoinCountChanged.Broadcast(CollectedCoins, TotalCoins);
}
