# Multi-Sphere Trace System

## Overview

A directional multi-sphere trace system developed in Unreal Engine 5 using C++. This project demonstrates how to detect multiple actors within a swept collision volume while preventing duplicate detections and repeated logging across frames.

## Features

- Directional sphere sweeping using SweepMultiByChannel.
- Detection of multiple actors within a single sweep.
- Blocking and overlapping hit identification.
- Dynamic debug visualization using capsules and lines.
- Duplicate actor prevention.
- Frame-to-frame actor tracking.
- Detection of actors reentering the sweep area.
- Reusable functions for collision queries and debug visualization.

## How It Works

The actor performs a sphere sweep every frame using its forward vector, trace distance, and sphere radius.

Collision results are stored in a TArray of FHitResult objects. Each result is processed using a range-based for loop.

Two arrays manage actor detection:

- CurrentHitActors: Stores unique actors detected during the current frame.
- PreviousHitActors: Stores actors detected during the previous frame.

Comparing these arrays allows the system to identify newly detected actors without repeatedly logging actors that remain inside the sweep.

## Debug Visualization

- Green: One or more collision results were detected.
- Red: No collision results were detected.

A debug capsule represents the requested sweep volume, while a debug line represents its center path.

## Collision Behavior

The system uses the Visibility collision channel.

- Overlap: Detects the actor and allows the sweep to continue.
- Block: Detects the blocking hit and stops further sweep detection.
- Ignore: Excludes the component from detection.

## C++ and Unreal Engine Concepts Practiced

- TArray
- Actor pointers
- Const references
- Range-based for loops
- Contains() and Add()
- FHitResult
- FCollisionShape
- FCollisionQueryParams
- SweepMultiByChannel()
- FVector mathematics
- FQuat rotation
- DrawDebugCapsule()
- DrawDebugLine()
- State tracking between frames
- Function reusability

## Potential Gameplay Applications

- Melee combat systems
- Multi-target attacks
- Enemy detection
- Area-based abilities
- Interaction detection
- Environmental collision queries

## Testing

The system was tested using multiple cube actors configured with overlapping and blocking collision responses.

Testing confirmed that multiple actors could be detected, continuous logging was prevented, and actors could be detected again after leaving and reentering the sweep.

## Development Environment

- Unreal Engine 5
- C++
- Visual Studio

## Project Purpose

This project was developed as part of my ongoing C++ and Unreal Engine gameplay programming portfolio to strengthen my understanding of collision detection, reusable gameplay systems, and efficient actor processing.
