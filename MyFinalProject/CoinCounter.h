
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CoinCounter.generated.h"

// Delegate that sends the collected and total coin counts
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnCoinCountChanged,
	int32, CollectedCoins,
	int32, TotalCoins
);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class MYFINALPROJECT_API UCoinCounter: public UActorComponent
{
	GENERATED_BODY()

public:

	UCoinCounter();

protected:

	virtual void BeginPlay() override;

private:

	// Number of coins collected by the player
	UPROPERTY(VisibleAnywhere, Category = "Coins")
	int32 CollectedCoins = 0;

	// Total number of coins placed in the level
	UPROPERTY(VisibleAnywhere, Category = "Coins")
	int32 TotalCoins = 0;

public:

	// Called whenever the player collects a coin
	void AddCoin();

	// Broadcasts the updated coin count to the HUD
	UPROPERTY(BlueprintAssignable, Category = "Coins")
	FOnCoinCountChanged OnCoinCountChanged;

	// Functions to retrieve the current values
	int32 GetCollectedCoins() const { return CollectedCoins; }

	int32 GetTotalCoins() const { return TotalCoins; }
};
