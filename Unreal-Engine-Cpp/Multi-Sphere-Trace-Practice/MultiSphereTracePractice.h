#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MultiSphereTracePractice.generated.h"

UCLASS()
class CPPGAMEPLAYPRACTICE_API AMultiSphereTracePractice : public AActor
{
    GENERATED_BODY()

public:
    AMultiSphereTracePractice();

protected:
    virtual void BeginPlay() override;

private:
    // Distance and radius of the sphere sweep.
    float TraceDistance;
    float SphereRadius;

    // Stores actors detected during the previous frame.
    TArray<AActor*> PreviousHitActors;

    // Performs a directional sphere sweep and processes multiple hits.
    void PerformMultiSphereTrace(
        float Distance,
        float Radius
    );

    // Visualizes the sphere sweep using a capsule and center line.
    void DrawSphereSweepDebug(
        const FVector& Start,
        const FVector& End,
        float Radius,
        FColor Color
    );

public:
    virtual void Tick(float DeltaTime) override;
};
