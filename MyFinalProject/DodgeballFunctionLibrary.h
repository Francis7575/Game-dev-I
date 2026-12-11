#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "DodgeballFunctionLibrary.generated.h"

UCLASS()

class MYFINALPROJECT_API UDodgeballFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	// Can we see the given actor?
	// static: called on the class (UDodgeballFunctionLibrary:: CanSeeActor), no object needed.
	// World and location replace what the enemy used to get from "this"
	static bool CanSeeActor(const UWorld* World, 
									FVector Location,
									const AActor* TargetActor,
									const TArray<const AActor*> &IgnoreActors = TArray<const AActor*>());
	
};