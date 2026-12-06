
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageDealer.generated.h"

UCLASS()
class CPPGAMEPLAYPRACTICE_API ADamageDealer : public AActor
{
    GENERATED_BODY()

public:
    ADamageDealer();

protected:
    virtual void BeginPlay() override;

private:
    float DamageAmount = 25.0f;

    // Allows a target actor to be assigned through the editor.
    UPROPERTY(EditInstanceOnly, Category = "Damage")
    AActor* TargetActor = nullptr;

    // Stores the handle used to manage the repeating damage timer.
    FTimerHandle DamageTimerHandle;

    // Applies damage to the assigned target.
    void DealDamage();
};
