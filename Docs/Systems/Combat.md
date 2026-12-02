# Combat System

## What it does

Handles melee hit detection, damage application, and the combo step system. The same detection component is shared between players and enemies.

## Key Classes

| Class | Role |
|-------|------|
| `UNSMeleeHitDetector` | ActorComponent — sphere-sweep hit detection during active swing |
| `UUNSCombatLibrary` | Static helpers for applying damage effects to a target's ASC |
| `UUNSComboAbility` | Ability that drives UNSMeleeHitDetector per combo step |
| `UNSComboData` | DataAsset — defines steps, hit windows, montages per combo |

## Melee Hit Detection Flow

```
Combo ability activates
  → ActivateStepHitWindow(StepIndex)
  → UNSMeleeHitDetector ticks (sphere-sweep each frame)
  → Hit detected → OnMeleeHit delegate fires
  → Ability receives hit, calls UUNSCombatLibrary
  → DamageEffectClass (UGameplayEffect) applied to target ASC
```

`HittableObjectTypes` is configured in the editor per-character — includes both `Pawn` and `WorldDynamic` so the same component hits destructibles.

## Damage Application

Damage is applied as a `UGameplayEffect` via `UUNSCombatLibrary`. The effect class (`DamageEffectClass`) is set on the ability or the character BP. This keeps damage calculation inside GAS (modifiers, resistances, etc. all work automatically).

## Mage Variant

`UUNSMageComboAbility` overrides `ExecuteStepAction` — instead of activating the hit detector, it spawns a projectile. The combo data structure is the same; only the step action differs.

## Gotchas

- `UNSMeleeHitDetector` must be told when to be active — it does nothing outside a hit window
- `HittableObjectTypes` is set in the **editor** on the component, not in code — easy to forget when adding new hittable object types
- Double-hit prevention is per-swing, tracked in the component — cleared when the window ends

## Related Systems

[[GAS]]
[[Destruction]]
