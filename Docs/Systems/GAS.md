# Gameplay Ability System (GAS)

## What it does

Handles all character abilities, attributes, and gameplay effects. Every ability, damage number, and stat modifier flows through GAS.

## Key Classes

| Class | Role |
|-------|------|
| `UUNSAbilitySystemComponent` | Custom ASC — maps input tags to ability handles |
| `UUNSAttributeSet` | Health, MaxHealth, MoveSpeed, MoveSpeedMultiplier |
| `UUNSBaseAbility` | Base class for all abilities — cooldown helpers, montage binding, UI event tags |
| `UUNSComboAbility` | Drives the melee combo system, frame-by-frame hit detection |
| `UUNSMageComboAbility` | Overrides `ExecuteStepAction` to spawn projectiles instead of swinging |
| `UNSGameplayTags` | Central tag registry — `UNSGameplayTags.h` / `.cpp` |

## Input → Ability Flow

```
Player Input (Enhanced Input)
  → AbilityInputTagPressed(FGameplayTag)   [e.g. Input.Attack]
  → UUNSAbilitySystemComponent::InputBoundAbilities map
  → FGameplayAbilitySpecHandle
  → Ability activates
```

`InputBoundAbilities` is a `TMap<FGameplayTag, FGameplayAbilitySpecHandle>` on the ASC. Abilities are bound at grant time.

## Attributes

All replicated with `OnRep_` notifies. Set by applying `DefaultAttributesEffect` in `PossessedBy`.

| Attribute | Notes |
|-----------|-------|
| `Health` | Current HP |
| `MaxHealth` | Cap for Health |
| `MoveSpeed` | Base movement speed |
| `MoveSpeedMultiplier` | Scales MoveSpeed (used by dash, slow effects) |

## Gameplay Tags

- Declared: `UE_DECLARE_GAMEPLAY_TAG_EXTERN` in `UNSGameplayTags.h`
- Defined: in `UNSGameplayTags.cpp`
- **Never use raw `FName` strings** — always reference via `UNSGameplayTags::` namespace constants

## Combo System

`UUNSComboAbility` is the most complex ability:
1. Reads step definitions from `UNSComboData` DataAsset
2. Each step defines a hit window (start/end frame)
3. During the window, drives `UNSMeleeHitDetector` tick-by-tick
4. On hit → `OnMeleeHit` delegate → damage application

## Gotchas

- GAS init differs between player and enemy — see [[Architecture]] for the full table
- Abilities are granted **server-only** in `PossessedBy`; never grant on clients
- Attribute `OnRep_` callbacks run on clients — use them only for cosmetic updates, not logic

## Related Systems

[[Architecture]]
[[Combat]]
[[Networking]]
