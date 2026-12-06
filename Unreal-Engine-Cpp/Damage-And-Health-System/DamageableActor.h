
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageableActor.generated.h"

UCLASS()
class CPPGAMEPLAYPRACTICE_API ADamageableActor : public AActor
{
    GENERATED_BODY()

public:
    ADamageableActor();

    // Overrides Unreal's built-in damage receiving function.
    virtual float TakeDamage(
        float DamageAmount,
        const FDamageEvent& DamageEvent,
        AController* EventInstigator,
        AActor* DamageCauser
    ) override;

private:
    float MaxHealth;
    float CurrentHealth;

    // Handles actor destruction when health reaches zero.
    void HandleDeath();
};
