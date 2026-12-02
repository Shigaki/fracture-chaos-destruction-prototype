# AI System

## What it does

Enemy behavior is driven by a Blueprinted StateTree, not C++ BehaviorTrees. The controller handles perception and focus; all behavior logic lives in the StateTree asset.

## Key Classes

| Class | Role |
|-------|------|
| `AUNSEnemyAIController` | Owns perception and StateTree; updates `CurrentTarget` on the pawn |
| `UAIPerceptionComponent` | Sight sense — detects and loses players |
| `UStateTreeComponent` | Runs the behavior StateTree; started via `StartLogic()` in `OnPossess` |
| `AUNSEnemyCharacter` | Pawn — stores `CurrentTarget (AActor*)` set by the controller |

## Perception Config

| Parameter | Value |
|-----------|-------|
| Sense | Sight |
| Detection radius | 2000 |
| FOV | 80° |
| Lose sight radius | 2500 |

On perception update: controller sets `CurrentTarget` on the pawn and calls `SetFocus`.

## Startup Flow

```
AUNSEnemyAIController::OnPossess (authority only)
  → UAIPerceptionComponent registered
  → UStateTreeComponent::StartLogic()
  → StateTree begins running (Blueprint asset)
```

StateTree is started **authority-only**. Clients do not run AI logic.

## Behavior Logic

All behavior (patrol, chase, attack, flee) is defined in **Blueprint StateTrees** using the GameplayStateTree plugin. To modify enemy behavior, open the StateTree asset in the editor — no C++ changes needed for behavior tweaks.

## Gotchas

- StateTree is started in `OnPossess`, not `BeginPlay` — the pawn must be possessed first
- `CurrentTarget` is an `AActor*` on the pawn, not on the controller — read it from the pawn in StateTree tasks
- Perception component is **authority-only** — clients don't receive perception updates

## Related Systems

[[Architecture]]
[[Combat]]
