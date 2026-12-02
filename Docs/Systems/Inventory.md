# Inventory System

## What it does

Handles item pickup, holding, throwing, and charge-throw. Uses client-side prediction for pickup with server authority for actual state changes.

## Key Classes

| Class | Role |
|-------|------|
| `UUNSInventoryComponent` | Component on AUNSPlayerCharacter — manages held item state |
| `UNSInventorySettings` | Config class — throw strength, charge time (DefaultGame.ini) |

## Config (DefaultGame.ini → UNSInventorySettings)

| Setting | Effect |
|---------|--------|
| Throw strength | Base impulse applied on throw |
| Charge time | Duration to reach max throw strength |

## Item Lifecycle

```
Player looks at item (InteractTrace)
  → Predict_PickupItem (client predicts)
  → Server_PickupItem RPC
  → Server validates + sets item owner (authority)
  → Item replicates to all clients as held

Player throws:
  → Charge begins (hold input)
  → Release → Server_ThrowItem with charge ratio
  → Server applies impulse proportional to charge
```

## Prediction Pattern

`Predict_PickupItem` runs on the client immediately for responsiveness, then confirms/corrects via the server RPC. This is the same pattern used for dash — see [[Networking]].

## Interaction

Pickup relies on the `InteractTrace` collision channel (set in `DefaultEngine.ini`) for range queries. The interactable interface (`UNSInteractableInterface`) and interactor component (`UNSInteractorComponent`) on `AUNSPlayerCharacter` handle the trace and trigger.

## Gotchas

- Item ownership is **authority-only** — clients must never set item owner directly
- Charge throw strength is clamped on the server — client cannot send an out-of-range value
- `InteractTrace` channel must be set on both the item actor and the query — easy to miss on new item types

## Related Systems

[[Networking]]
