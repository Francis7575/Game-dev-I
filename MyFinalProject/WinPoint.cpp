
#include "WinPoint.h"

#include "DodgeballPlayerController.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AWinPoint::AWinPoint()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = RootScene;
	
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision Box"));
	CollisionBox->SetupAttachment(RootComponent);
	
	// Set the BoxExtent property for the CollisionBox to 60 units in all axes
	// This will cause the BoxComponent to have a size of 120 units in all directions
	CollisionBox->SetBoxExtent(FVector(60.0F, 60.0F, 60.0F));
	
	// Offset its relative position on the Z-ais by 120 units
	CollisionBox->SetRelativeLocation(FVector(0.0F, 0.0F, 120.0F));
	
	// Bind the OnBeginOverlap function we wrote to the BoxComponent's OnComponentBeginOverlap
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &AWinPoint::OnBeginOverlap);
}

// Called when the game starts or when spawned
void AWinPoint::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWinPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWinPoint::OnBeginOverlap(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
)
{
	// Make sure victory only triggers once
	if (bVictoryTriggered)
	{
		return;
	}

	// Check if the correct character entered
	if (OtherActor && TargetCharacterClass &&
		OtherActor->IsA(TargetCharacterClass))
	{
		if (ACharacter* PlayerCharacter = Cast<ACharacter>(OtherActor))
		{
			if (ADodgeballPlayerController* PlayerController =
				Cast<ADodgeballPlayerController>(
					PlayerCharacter->GetController()))
			{
				bVictoryTriggered = true;

				// Play victory sound
				if (VictorySound)
				{
					UGameplayStatics::PlaySound2D(
						this,
						VictorySound
					);
				}

				// Display victory widget
				PlayerController->ShowWinWidget();
			}
		}
	}
}