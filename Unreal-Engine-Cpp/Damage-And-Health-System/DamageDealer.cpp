
#include "DamageDealer.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ADamageDealer::ADamageDealer()
{
    // Damage is handled by a timer rather than Tick.
    PrimaryActorTick.bCanEverTick = false;
}

void ADamageDealer::BeginPlay()
{
    Super::BeginPlay();

    // Apply damage every two seconds using a repeating timer.
    GetWorldTimerManager().SetTimer(
        DamageTimerHandle,
        this,
        &ADamageDealer::DealDamage,
        2.0f,
        true
    );
}

void ADamageDealer::DealDamage()
{
    // Ensure the target exists and has not been marked for destruction.
    if (IsValid(TargetActor))
    {
        // Send damage through Unreal's built-in damage system.
        UGameplayStatics::ApplyDamage(
            TargetActor,
            DamageAmount,
            nullptr,
            this,
            nullptr
        );
    }
    else
    {
        // Stop the timer when there is no longer a valid target.
        GetWorldTimerManager().ClearTimer(DamageTimerHandle);
    }
}
