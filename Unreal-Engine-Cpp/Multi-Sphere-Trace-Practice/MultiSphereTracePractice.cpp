#include "MultiSphereTracePractice.h"
#include "DrawDebugHelpers.h"

AMultiSphereTracePractice::AMultiSphereTracePractice()
{
    // Enable continuous tracing every frame.
    PrimaryActorTick.bCanEverTick = true;
}

void AMultiSphereTracePractice::BeginPlay()
{
    Super::BeginPlay();

    // Set the default sweep distance and sphere radius.
    TraceDistance = 500.0f;
    SphereRadius = 50.0f;
}

void AMultiSphereTracePractice::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    PerformMultiSphereTrace(TraceDistance, SphereRadius);
}

void AMultiSphereTracePractice::PerformMultiSphereTrace(
    float Distance,
    float Radius
)
{
    // Calculate the sweep's starting and ending positions.
    FVector TraceStart = GetActorLocation();
    FVector TraceEnd = TraceStart + (GetActorForwardVector() * Distance);

    // Create the collision shape used for the sweep.
    FCollisionShape SphereShape = FCollisionShape::MakeSphere(Radius);

    // Stores all collision results returned by the sweep.
    TArray<FHitResult> HitResults;

    FCollisionQueryParams QueryParams;

    // Stores unique actors detected during the current frame.
    TArray<AActor*> CurrentHitActors;

    // Prevent the trace from detecting its own actor.
    QueryParams.AddIgnoredActor(this);

    // Detect overlapping hits up to and including the first blocking hit.
    GetWorld()->SweepMultiByChannel(
        HitResults,
        TraceStart,
        TraceEnd,
        FQuat::Identity,
        ECC_Visibility,
        SphereShape,
        QueryParams
    );

    // Check the results array because overlap hits do not require
    // the sweep to return true.
    if (HitResults.Num() > 0)
    {
        // Draw the requested sweep area green when a hit is detected.
        DrawSphereSweepDebug(
            TraceStart,
            TraceEnd,
            Radius,
            FColor::Green
        );

        // Process each collision result without copying it.
        for (const FHitResult& Hit : HitResults)
        {
            AActor* HitActor = Hit.GetActor();

            // Validate the actor and prevent duplicate processing
            // when multiple components belong to the same actor.
            if (HitActor && !CurrentHitActors.Contains(HitActor))
            {
                CurrentHitActors.Add(HitActor);

                // Only log actors that were not detected
                // during the previous frame.
                if (!PreviousHitActors.Contains(HitActor))
                {
                    FString ActorName = HitActor->GetName();

                    UE_LOG(LogTemp, Warning, TEXT("Actor Hit: %s"), *ActorName);

                    // Identify the collision response of this hit.
                    if (Hit.bBlockingHit)
                    {
                        UE_LOG(LogTemp, Warning, TEXT("Blocking Hit"));
                    }
                    else
                    {
                        UE_LOG(LogTemp, Warning, TEXT("Overlap Hit"));
                    }
                }
            }
        }
    }
    else
    {
        // Draw the sweep red when no collisions are detected.
        DrawSphereSweepDebug(
            TraceStart,
            TraceEnd,
            Radius,
            FColor::Red
        );
    }

    // Save the current actors for comparison during the next frame.
    // If no actors were detected, the previous array becomes empty.
    PreviousHitActors = CurrentHitActors;
}

void AMultiSphereTracePractice::DrawSphereSweepDebug(
    const FVector& Start,
    const FVector& End,
    float Radius,
    FColor Color
)
{
    // Calculate the capsule's center and half-height.
    FVector CapsuleCenter = (Start + End) / 2.0f;
    float CapsuleHalfHeight = FVector::Dist(Start, End) / 2.0f + Radius;

    // Calculate the sweep direction and align the capsule with it.
    FVector Direction = (End - Start).GetSafeNormal();
    FQuat CapsuleRotation = FQuat::FindBetweenNormals(
        FVector::UpVector,
        Direction
    );

    // Visualize the volume covered by the requested sphere sweep.
    DrawDebugCapsule(
        GetWorld(),
        CapsuleCenter,
        CapsuleHalfHeight,
        Radius,
        CapsuleRotation,
        Color,
        false,
        0.0f,
        0,
        2.0f
    );

    // Visualize the center path of the sphere sweep.
    DrawDebugLine(
        GetWorld(),
        Start,
        End,
        Color,
        false,
        0.0f,
        0,
        2.0f
    );
}
