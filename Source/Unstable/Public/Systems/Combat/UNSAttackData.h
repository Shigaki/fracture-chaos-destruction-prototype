#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "UNSAttackData.generated.h"

class UGameplayEffect;
class AUNSBaseProjectile;

// Describes a single attack's swing/hit shape. Shared by every attack ability — light combo steps
// (UNSComboSequenceData::Steps), Charged Light/Heavy (UUNSChargedAttackAbility::BaseStep), the plain
// Heavy tap (UUNSHeavyAttackAbility::AttackStep), and Dash-Attack (UUNSDashAttackAbility::AttackStep).
USTRUCT(BlueprintType)
struct FNSAttackStep
{
    GENERATED_BODY()

    // Animation to play for this step. Place a Hit Window anim notify state on the
    // montage timeline to drive the damage window — the ability listens for
    // Event.Ability.HitWindow.Begin / End on the avatar's ASC.
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TObjectPtr<UAnimMontage> AttackMontage;

    // Seconds into montage when the combo input buffer starts capturing presses. Presses before
    // this are dropped, not buffered — can't cancel/buffer during startup/active frames.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
    float ComboInputWindowStart = 0.4f;

    // Seconds into montage when a buffered press (if any) actually starts the next combo step.
    // Fixed regardless of exactly when within [ComboInputWindowStart, ComboAdvanceTime] the player
    // pressed — keeps combo-continuation timing consistent instead of press-timing-dependent. Must
    // be >= ComboInputWindowStart and <= the montage's natural length.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
    float ComboAdvanceTime = 0.5f;

    // Swing arc in degrees — 90 is standard, 180 is wide cleave
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0", ClampMax = "360.0"))
    float SwingArcDegrees = 90.0f;

    // Radius of each overlap sphere along the arc
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float SwingRadius = 80.0f;

    // Impulse force applied to destructibles hit in this step
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float ImpactForce = 800000.0f;

    // Projectile to spawn on this step — if set, the step fires projectiles in addition to (or,
    // by default, instead of — see bAlsoMeleeSwing) a melee sweep.
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TSubclassOf<AUNSBaseProjectile> ProjectileClass;

    // When ProjectileClass is set, the step fires projectiles only — no melee sweep — unless this
    // is enabled, in which case it does both (e.g. a sword swing with a spell-infused aftershock
    // bolt). Ignored when ProjectileClass is unset — a step with no projectile always melee-sweeps.
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition="ProjectileClass", EditConditionHides))
    bool bAlsoMeleeSwing = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "1", EditCondition="ProjectileClass", EditConditionHides))
    int32 ProjectileCount = 1;

    // Seconds between projectile spawns in a burst — first always fires instantly
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0", EditCondition="ProjectileClass", EditConditionHides))
    float ProjectileSpawnInterval = 0.08f;

    // Degrees between projectiles when count > 1
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (EditCondition="ProjectileClass", EditConditionHides))
    float ProjectileArcSpread = 20.0f;

    // Tag applied to owner during hit window
    // Other systems can react to this (e.g. parry checks)
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FGameplayTagContainer ActiveHitTags;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    TSubclassOf<UGameplayEffect> DamageEffect;

    // Knockback speed override for heavy hits — 0 means use DefaultKnockbackSpeed from UUNSAttributeSet
    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.0"))
    float KnockbackSpeed = 0.f;
};

// The Light attack's multi-step chain — assigned to UUNSLightAttackAbility::LightAttackData.
UCLASS(BlueprintType)
class UNSTABLE_API UNSComboSequenceData : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
    TArray<FNSAttackStep> Steps;

    // How long after last hit completes before the combo resets
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo")
    float ComboResetDelay = 0.6f;
};
