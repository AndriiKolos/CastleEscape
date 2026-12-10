# Castle Escape

A first-person puzzle game set in a dark medieval castle, built in **Unreal Engine 5.6 with C++**. To escape, the player finds key items, places them into locks, holds pressure plates down with objects, and gets past traps: spikes, falling floors and rotating obstacles. A candle the player picks up lights the way through the dark halls.

## What I built

- **A trigger-driven mechanics system.** I made `UBaseComponent`, an abstract ActorComponent with a virtual `SetShouldMove()`. Every level mechanic inherits from it: doors, rotators, spikes, falling floors and the candle. A trigger stores a pointer to the base class and calls `SetShouldMove()` without knowing which mechanic it drives. Adding a new trap takes one new component, with no change to the triggers.
- **Two kinds of triggers built on one component.** `UTriggerComponent` extends `UBoxComponent`:
  - **Pressure plate.** It counts the actors tagged as activators that stand on it, so several objects can hold it down. It releases only when the last one leaves.
  - **Scripted trigger.** It is fired from code, for example by a lock when the right key is placed in it.
- **Locks and keys.** `ALock` holds a trigger and a key mesh. The player places a matching item from the inventory to open the linked mechanism, or takes the item back to close it again.
- **Spike trap** (`USpikesComponent`). When triggered, the spikes move toward the player. If they reach their end position, the level restarts.
- **Falling floor** (`UFallingFloorComponent`). Floor tiles drop when their trigger fires, so the player has to keep moving.
- **Rotating obstacles** (`URotatorComponent`). Parts of the level rotate at a set speed while their trigger is active.
- **Movers** (`UMover`). Doors, walls and platforms slide to an offset and back. Movement is frame-rate independent, using `VInterpConstantTo` with a speed calculated from distance and time.
- **Candle and lighting.** The player picks up a candle, which turns on a candle mesh and a point light on the character. Together with the level lighting, it guides the player through dark areas to the key objects and the exit.
- **Interaction and inventory.** The player interacts through a sphere sweep from the camera on a custom collision channel. Picked-up items go into a simple inventory, and locks check it for the right key.

## Design decisions

- **Triggers that do not depend on concrete mechanics.** Triggers talk to the abstract `UBaseComponent` through a virtual method. The same trigger works with any mechanic through polymorphism, and new traps need no changes in the trigger code.
- **A pressure plate that holds while anything stands on it.** An activator counter keeps the plate active until the last object leaves, so the plate does not switch off when one of several objects is removed.
- **Forgiving interaction.** A sphere sweep with a configurable radius, instead of a thin line trace, makes small items and locks easy to hit.
- **Reversible locks.** The player can take a key back out of a lock, which closes the mechanism again, so a wrong move never blocks the puzzle.
- **Frame-rate independent movement.** Movers, spikes and falling floors use constant-speed interpolation scaled by `DeltaTime`, so they take the same time on any PC.

## Architecture

```mermaid
classDiagram
    UActorComponent <|-- UBaseComponent
    UBaseComponent <|-- UMover
    UBaseComponent <|-- URotatorComponent
    UBaseComponent <|-- USpikesComponent
    UBaseComponent <|-- UFallingFloorComponent
    UBaseComponent <|-- UCandleComponent
    UBoxComponent <|-- UTriggerComponent
    UTriggerComponent --> UBaseComponent : SetShouldMove()
    ALock *-- UTriggerComponent
    class UBaseComponent {
        <<abstract>>
        +SetShouldMove(bool)
    }
```

| Class | Role |
| --- | --- |
| `UBaseComponent` | Abstract parent of every triggerable mechanic |
| `UTriggerComponent` | Pressure plate or scripted trigger that drives a mechanic |
| `UMover`, `URotatorComponent` | Moving and rotating parts of the level |
| `USpikesComponent`, `UFallingFloorComponent` | Traps |
| `UCandleComponent` | Candle visibility |
| `ALock`, `ACollectableItem` | Keys, locks and pickups |
| `ADungeonEscapeCharacter` | First-person character, interaction, inventory |

## Tech

Unreal Engine 5.6 · C++ · ActorComponents · Inheritance and polymorphism · Collision and overlap events · Sphere sweeps · Enhanced Input · Lumen lighting

## How to run

1. Install Unreal Engine 5.6 and Visual Studio 2022 with the "Game development with C++" workload.
2. Clone the repository.
3. Right-click `DungeonEscape.uproject` and choose **Generate Visual Studio project files**.
4. Open the `.sln`, build the **Development Editor** configuration, and open the project.
5. Open the main map and press Play.

---

Based on the "Dungeon Escape" project from the [GameDev.tv Unreal 5 C++ Developer](https://gamedev.tv/courses/unreal-c-dev) course, extended with my own mechanics, traps and level design.

**Author:** Andrii Kolos · [LinkedIn](https://www.linkedin.com/in/andrii-kolos-63a959436/) · andreykolos46@gmail.com
