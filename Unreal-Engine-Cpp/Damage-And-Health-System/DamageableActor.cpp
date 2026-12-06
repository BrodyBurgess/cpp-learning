
#include "DamageableActor.h"

ADamageableActor::ADamageableActor()
{
    // This actor does not require per-frame updates.
    PrimaryActorTick.bCanEverTick = false;

    // Initialize health before gameplay begins.
    MaxHealth = 100.0f;
    CurrentHealth = MaxHealth;
}

float ADamageableActor::TakeDamage(
    float DamageAmount,
    const FDamageEvent& DamageEvent,
    AController* EventInstigator,
    AActor* DamageCauser
)
{
    // Execute Unreal's base damage handling and retrieve the damage amount.
    float ActualDamage = Super::TakeDamage(
        DamageAmount,
        DamageEvent,
        EventInstigator,
        DamageCauser
    );

    // Subtract incoming damage from the custom health variable.
    CurrentHealth -= ActualDamage;

    // Prevent health from exceeding its valid range.
    CurrentHealth = FMath::Clamp(
        CurrentHealth,
        0.0f,
        MaxHealth
    );

    // Handle death when no health remains.
    if (CurrentHealth <= 0.0f)
    {
        HandleDeath();
    }

    UE_LOG(LogTemp, Warning, TEXT("Current Health %f"), CurrentHealth);

    return ActualDamage;
}

void ADamageableActor::HandleDeath()
{
    UE_LOG(LogTemp, Warning, TEXT("Actor has died"));

    // Remove this actor from the level.
    Destroy();
}
