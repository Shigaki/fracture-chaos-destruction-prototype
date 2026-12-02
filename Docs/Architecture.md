# Architecture Overview

## Character Hierarchy

```
ACharacter + IAbilitySystemInterface
  └── AUNSCharacter          — GAS owner (ASC + AttributeSet + DefaultAttributesEffect)
        ├── AUNSPlayerCharacter  — Enhanced Input, Inventory, Interactor, Dash RPC validation
        └── AUNSEnemyCharacter   — CurrentTarget (AActor*), possessed by AUNSEnemyAIController
```

## GAS Initialization Flow

Initialization is different for players and enemies:

| | Server | Client |
|---|---|---|
| **Player** | Abilities granted in `PossessedBy` | ASC initialized on `OnRep_PlayerState` |
| **Enemy** | Fully server-side in `PossessedBy` | N/A |

## Module Layout

Single C++ module: `Source/Unstable/`

Key subsystems:
- `AbilitySystem/` — ASC, AttributeSet, abilities, gameplay tags
- `Character/` — AUNSCharacter, AUNSPlayerCharacter, AUNSEnemyCharacter
- `AI/` — AUNSEnemyAIController
- `Combat/` — hit detector, combat library
- `Inventory/` — UUNSInventoryComponent
- `Interaction/` — interactable interface, interactor component
- `Destruction/` — AUNSDestructibleActor

## Related Systems

[[GAS]]
[[AI]]
[[Combat]]
[[Networking]]
[[Inventory]]
[[Destruction]]
