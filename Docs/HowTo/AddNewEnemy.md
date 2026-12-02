# How To: Add a New Enemy

## 1. Create the Character Class (if needed)

Most enemies can be Blueprint subclasses of `AUNSEnemyCharacter`. Only create a new C++ subclass if the enemy needs unique C++ behavior.

## 2. Create the Blueprint

- Subclass `AUNSEnemyCharacter` (or your C++ subclass)
- Set the Skeletal Mesh, Animation Blueprint
- Add `UNSMeleeHitDetector` component if the enemy uses melee — set `HittableObjectTypes` to include `Pawn` (and `WorldDynamic` if it should hit destructibles)

## 3. Set Up the AI Controller

`AUNSEnemyAIController` is shared across all enemies. Make sure the character BP's **AI Controller Class** is set to `AUNSEnemyAIController`.

Perception config (sight radius, FOV, lose-sight radius) is set on the controller — override in BP if this enemy needs different values.

## 4. Create the StateTree

- Create a new StateTree asset (GameplayStateTree plugin)
- Set the **Schema** to your enemy's pawn class
- Implement states: Idle, Chase, Attack, etc.
- `CurrentTarget` is available on the pawn (`AUNSEnemyCharacter::CurrentTarget`) — use it in StateTree tasks to drive movement and combat

Assign the StateTree asset to the `UStateTreeComponent` on the AI controller (or override per BP if needed).

## 5. Grant Abilities

In the enemy's `PossessedBy` (or in the base `AUNSCharacter::PossessedBy` if all enemies share the ability), grant abilities the same way as players — see [[AddNewAbility]] step 3.

Enemy abilities are triggered from StateTree tasks, not from player input. Call `AbilitySystemComponent->TryActivateAbilitiesByTag(Tag)` from the task.

## 6. Set DefaultAttributesEffect

In the character BP, assign a `DefaultAttributesEffect` (a `UGameplayEffect`) that sets starting Health, MaxHealth, MoveSpeed. The base class applies this in `PossessedBy`.

## 7. Verify

- Place the enemy in `L_Sandbox`
- Confirm the StateTree starts (check output log for `StartLogic`)
- Confirm perception fires (walk into sight radius, check log)
- Confirm it attacks and damages the player

## Related

[[AI]]
[[GAS]]
[[Combat]]
