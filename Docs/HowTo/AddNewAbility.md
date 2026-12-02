# How To: Add a New Ability

## 1. Create the C++ Class

Subclass `UUNSBaseAbility` (or `UUNSComboAbility` for melee combos):

```cpp
UCLASS()
class UNSTABLE_API UUNSMyAbility : public UUNSBaseAbility
{
    GENERATED_BODY()

public:
    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayAbilityActivationInfo ActivationInfo,
        const FGameplayEventData* TriggerEventData) override;
};
```

## 2. Declare a Gameplay Tag

In `UNSGameplayTags.h`:
```cpp
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_Ability_MyAbility);
```

In `UNSGameplayTags.cpp`:
```cpp
UE_DEFINE_GAMEPLAY_TAG(TAG_Ability_MyAbility, "Ability.MyAbility");
```

If it's player-input-driven, also add an input tag:
```cpp
UE_DEFINE_GAMEPLAY_TAG(TAG_Input_MyAbility, "Input.MyAbility");
```

## 3. Grant the Ability in PossessedBy

In `AUNSCharacter::PossessedBy` (server only):

```cpp
if (HasAuthority())
{
    AbilitySystemComponent->GiveAbility(
        FGameplayAbilitySpec(UUNSMyAbility::StaticClass(), 1, INDEX_NONE, this));
}
```

For player abilities with input binding, use the ASC's `GiveAbilityAndBindInput` or bind after granting via `AbilityInputTagPressed`.

## 4. Bind Input (Player Abilities Only)

In `AUNSPlayerCharacter`, map the input action to the tag so the ASC bridge fires:

```cpp
// In SetupPlayerInputComponent or the Enhanced Input binding
InputComponent->BindAction(MyAbilityAction, ETriggerEvent::Triggered, this,
    &AUNSPlayerCharacter::OnMyAbilityInput);

void AUNSPlayerCharacter::OnMyAbilityInput()
{
    AbilitySystemComponent->AbilityInputTagPressed(TAG_Input_MyAbility);
}
```

## 5. Implement the Ability Logic

Inside `ActivateAbility`, use the helpers from `UUNSBaseAbility`:
- `PlayMontageAndWaitForEvent` — play anim + get notifies back
- `CommitAbility` — consume cost + cooldown
- `EndAbility` — always call this when done (including cancellation)

Always call `EndAbility` in every exit path. If you forget, the ability stays "active" forever.

## 6. Verify

- Build and open the editor
- Find your character BP → Ability System → Default Abilities list
- Add your ability class if it's not granted dynamically
- Playtest in `L_Sandbox`, trigger the input, confirm activation in the output log

## Related

[[GAS]]
[[AddNewEnemy]]
