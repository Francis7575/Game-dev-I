
#include "Coin.h"
#include "Components/SphereComponent.h"
#include "GameFramework/Character.h"
#include "CoinCounter.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ACoin::ACoin()
{
	// Enable ticking every frame
	PrimaryActorTick.bCanEverTick = true;
	
	// Create the sphere collision component
	SphereComponent = CreateDefaultSubobject<USphereComponent>(
		TEXT("Sphere Collision")
	);

	// Set the sphere as the root component
	RootComponent = SphereComponent;

	// Set the collision radius to 25 units
	SphereComponent->SetSphereRadius(25.0f);

	// Configure the sphere to detect overlaps with other objects
	SphereComponent->SetCollisionProfileName(
		TEXT("OverlapAllDynamic")
	);

	// Bind the overlap event to our custom function
	SphereComponent->OnComponentBeginOverlap.AddDynamic(
		this,
		&ACoin::OnOverlapBegin
	);
}

// Called every frame
void ACoin::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Rotate the coin around its Z axis
	AddActorLocalRotation(
		FRotator(0.0f, RotationSpeed * DeltaTime, 0.0f)
	);
}


// Called when another actor enters the coin's collision sphere
void ACoin::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	// Check that the overlapping actor exists and is a character
	if (OtherActor && OtherActor->IsA(ACharacter::StaticClass()))
	{
		ACharacter* PlayerCharacter = Cast<ACharacter>(OtherActor);

		if (PlayerCharacter)
		{
			UCoinCounter* CoinCounter =
				PlayerCharacter->FindComponentByClass<UCoinCounter>();

			if (CoinCounter)
			{
				CoinCounter->AddCoin();
			}

			// Play collection sound
			if (CoinCollectSound)
			{
				UGameplayStatics::PlaySoundAtLocation(
					this,
					CoinCollectSound,
					GetActorLocation()
				);
			}
			
			// Destroy coin
			Destroy();
		}
	}
}
