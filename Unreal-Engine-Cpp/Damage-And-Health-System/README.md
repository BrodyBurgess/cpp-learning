
# Unreal Engine C++ - Damage and Health System

## Overview

A C++ gameplay programming exercise demonstrating a custom
health system using Unreal Engine's built-in damage framework.

The project separates damage dealing from damage receiving,
allowing actors to communicate through Unreal's damage system
without requiring a direct dependency on a specific target class.

## Features

- Custom health management
- Unreal Engine's ApplyDamage and TakeDamage functions
- Virtual function overriding
- Repeating damage timers
- Member function pointers
- Editor-assigned actor references
- Health clamping
- Death handling and actor destruction
- Actor pointer validation
- Automatic timer cleanup when the target becomes invalid

## How It Works

### DamageableActor

The DamageableActor initializes with 100 health and overrides
Unreal's TakeDamage function to process incoming damage.

Health is clamped between zero and maximum health. When health
reaches zero, the actor executes its death handling function
and is destroyed.

### DamageDealer

The DamageDealer applies 25 damage to an assigned target
every two seconds using a repeating timer.

Before applying damage, the actor validates its target using
IsValid(). If the target is no longer valid, the timer is cleared.

## Expected Results

| Time | Remaining Health |
|------|------------------|
| 0 seconds | 100 |
| 2 seconds | 75 |
| 4 seconds | 50 |
| 6 seconds | 25 |
| 8 seconds | 0 - Actor destroyed |
| 10 seconds | Damage timer cleared |

## Setup

1. Add both C++ actor classes to an Unreal Engine project.
2. Compile the project.
3. Place a DamageableActor in the level.
4. Place a DamageDealer in the level.
5. Assign the DamageableActor to the DamageDealer's TargetActor
   property in the Details panel.
6. Start the game and observe the Output Log.

## Concepts Practiced

- C++ inheritance and polymorphism
- Static gameplay utility functions
- Virtual function overriding
- Actor pointers and object validation
- UPROPERTY and Unreal reflection
- Timer management
- Function pointers
- Encapsulation
- Reusable gameplay functions
- Actor lifecycle management

## Development Environment

- Unreal Engine 5.8
- C++
- Visual Studio

## Learning Objective

Understand how Unreal Engine communicates damage between actors
and how to implement a reusable custom health system.

This exercise provides a foundation for melee combat, ranged
combat, environmental hazards, and damage-over-time mechanics.
