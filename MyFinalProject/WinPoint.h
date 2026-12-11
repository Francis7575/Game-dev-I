// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WinPoint.generated.h"

UCLASS()
class MYFINALPROJECT_API AWinPoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWinPoint();
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick( float DeltaTime ) override;
	
	// Need a function that will listen to the BoxComponent's OnBeginOverlap event. This event 
	// will be called whenever an object enters the BoxComponent
	UFUNCTION() void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

private:
	// This SceneComponent property will act as the RootComponent, similar to what we did in the Wall C++ class.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = VictoryBox, meta = (AllowPrivateAccess = "true"))
	class USceneComponent* RootScene;
	
	// This box component will check for overlap events with the player character
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = VictoryBox, meta = (AllowPrivateAccess = "true"))
	class UBoxComponent* CollisionBox; 
	
	// So that we can set the Player's character type to be the one that triggers a victory in the game
	UPROPERTY(EditAnywhere, Category = VictoryBox)
	TSubclassOf<ACharacter> TargetCharacterClass;
	
	// Victory sound
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Victory|Audio", meta = (AllowPrivateAccess = "true"))
	USoundBase* VictorySound;

	// Prevent sound and victory widget from triggering repeatedly
	bool bVictoryTriggered = false;
};
