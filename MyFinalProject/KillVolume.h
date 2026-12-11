#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KillVolume.generated.h"

class UBoxComponent;
class ACharacter;

UCLASS()
class MYFINALPROJECT_API AKillVolume : public AActor
{
	GENERATED_BODY()

public:
	AKillVolume();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Kill Volume", meta = (AllowPrivateAccess = "true"))
	UBoxComponent* CollisionBox;

	UPROPERTY(EditAnywhere, Category = "Kill Volume")
	TSubclassOf<ACharacter> TargetCharacterClass;
	
	// Sound played when the player enters the KillVolume
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Kill Volume|Audio")
	USoundBase* FallSound;

	UFUNCTION()
	void OnBeginOverlap(
		UPrimitiveComponent* OverlappedComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

private:
	bool bDefeatTriggered = false;
};