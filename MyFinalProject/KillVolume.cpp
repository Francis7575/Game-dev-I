
#include "KillVolume.h"

#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "DodgeballPlayerController.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AKillVolume::AKillVolume()
{
    PrimaryActorTick.bCanEverTick = false;

    // Create collision box
    CollisionBox = CreateDefaultSubobject<UBoxComponent>(
        TEXT("Kill Collision Box")
    );

    // Set collision box as root component
    RootComponent = CollisionBox;

    // Set collision box size
    CollisionBox->SetBoxExtent(
        FVector(500.0f, 500.0f, 100.0f)
    );

    // Configure collision to detect overlapping actors
    CollisionBox->SetCollisionProfileName(
        TEXT("OverlapAllDynamic")
    );
}

// Called when the game starts
void AKillVolume::BeginPlay()
{
    Super::BeginPlay();

    // Bind overlap event
    CollisionBox->OnComponentBeginOverlap.AddDynamic(
        this,
        &AKillVolume::OnBeginOverlap
    );
}

// Called when another actor enters the KillVolume
void AKillVolume::OnBeginOverlap(
    UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
)
{
    // Prevent defeat from triggering multiple times
    if (bDefeatTriggered)
    {
        return;
    }

    // Check if the overlapping actor is the target character
    if (OtherActor && TargetCharacterClass &&
        OtherActor->IsA(TargetCharacterClass))
    {
        // Cast to player character
        if (ACharacter* PlayerCharacter = Cast<ACharacter>(OtherActor))
        {
            // Get the player's controller
            if (ADodgeballPlayerController* PlayerController =
                Cast<ADodgeballPlayerController>(
                    PlayerCharacter->GetController()))
            {
                // Mark defeat as triggered
                bDefeatTriggered = true;

                // Play fall sound
                if (FallSound)
                {
                    UGameplayStatics::PlaySound2D(
                        this,
                        FallSound
                    );
                }
                
                // Display existing defeated widget
                PlayerController->ShowRestartWidget();
            }
        }
    }
}
