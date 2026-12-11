#include "DodgeballFunctionLibrary.h"
#include "CollisionQueryParams.h"
#include "DrawDebugHelpers.h"

bool UDodgeballFunctionLibrary::CanSeeActor(const UWorld* World, 
									FVector Location,
									const AActor* TargetActor,
									const TArray<const AActor*> &IgnoreActors)
{
	// If TargetActor is nullptr, no valid actor to check
	if (TargetActor == nullptr)
		return false;
	
	// Object for storing the result of Line Trace
	FHitResult Hit;
	
	// Where the line Trace starts and ends
	FVector Start = Location;
	FVector End = TargetActor->GetActorLocation();
	
	// The trace channel we want to compare against
	ECollisionChannel Channel = ECollisionChannel::ECC_GameTraceChannel1;
	
	// Tell the Line Trace to ignore the actor that is executing this Line Trace and the target we are checking for
	// (the caller passes both in the IgnoreActors array)
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActors(IgnoreActors);
	
	// Execute the Line Trace
	World->LineTraceSingleByChannel(Hit, Start, End, Channel, QueryParams);
	
	// Show the line trace inside the game
	DrawDebugLine(World, Start, End, FColor::Red);
	
	// If there were a blocking hit, we can't see target
	return !Hit.bBlockingHit;
}
