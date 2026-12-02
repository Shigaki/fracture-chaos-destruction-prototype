// Fill out your copyright notice in the Description page of Project Settings.


#include "Systems/AbilitySystem/Abilities/UNSLightAttackAbility.h"

#include "AbilitySystemComponent.h"
#include "UNSGameplayTags.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "GameFramework/Character.h"
#include "Helpers/UNSCombatLibrary.h"
#include "SpawnableSkills/UNSBaseProjectile.h"
#include "Systems/AbilitySystem/UNSAbilitySystemComponent.h"
#include "Systems/AbilitySystem/Effects/UNSAttackingMovementEffect.h"
#include "Systems/Combat/UNSAttackData.h"
#include "Systems/Combat/UNSMeleeHitDetector.h"

UUNSLightAttackAbility::UUNSLightAttackAbility()
{
    FGameplayTagContainer Tags;
    Tags.AddTag(UNSGameplayTags::Ability_LightAttack);

    SetAssetTags(Tags);

    ActivationBlockedTags.AddTag(UNSGameplayTags::State_HoldingItem);
    ActivationBlockedTags.AddTag(UNSGameplayTags::State_Dashing);
    ActivationBlockedTags.AddTag(UNSGameplayTags::State_HitReact);
    ActivationBlockedTags.AddTag(UNSGameplayTags::State_Staggered);

    ActivationBlockedTags.AddTag(UNSGameplayTags::Cooldown_Attack_Light);

    CooldownDuration = 1.f;
    CooldownTag = UNSGameplayTags::Cooldown_Attack_Light;

    AttackingMovementEffect = UUNSAttackingMovementEffect::StaticClass();

    // Activation comes exclusively from UUNSAttackChainAbility's tap arbiter via this event —
    // not bound to Input.LightAttack directly, so it never races the arbiter for the initial press.
    FAbilityTriggerData LightTrigger;
    LightTrigger.TriggerTag = UNSGameplayTags::Event_Attack_TriggerLight;
    LightTrigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
    AbilityTriggers.Add(LightTrigger);
}

void UUNSLightAttackAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                       const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    CachedHandle = Handle;
    CachedActorInfo = ActorInfo;
    CachedActivationInfo = ActivationInfo;

    if (!IsValid(LightAttackData) || LightAttackData->Steps.Num() == 0)
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    if (const ACharacter* Owner = Cast<ACharacter>(ActorInfo->AvatarActor))
    {
        HitDetector = Owner->FindComponentByClass<UNSMeleeHitDetector>();
        if (IsValid(HitDetector))
        {
            HitDetector->OnMeleeHit.AddDynamic(this, &UUNSLightAttackAbility::OnHitDetected);
        }
    }

    CurrentStep = 0;
    bComboActive = true;

    // Deferred by one tick: this ability was just triggered by an Event.Attack.TriggerLight, and
    // the ASC processes ability-triggering and event-listener broadcast as two phases of handling
    // that SAME dispatch — registering ChainInputTask synchronously here would let it catch the
    // very event that caused this activation, firing OnChainInputReceived before this function
    // even returns and skipping straight to combo step 1. Deferring sidesteps the reentrancy.
    TWeakObjectPtr<UUNSLightAttackAbility> WeakThis(this);
    GetWorld()->GetTimerManager().SetTimerForNextTick([WeakThis]()
    {
        UUNSLightAttackAbility* Self = WeakThis.Get();
        if (!Self || !Self->bComboActive)
        {
            return;
        }

        // Stays alive for the whole combo lifetime — every subsequent Event.Attack.TriggerLight
        // while active (the coordinator's tap resolution) advances the combo step.
        Self->ChainInputTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
            Self, UNSGameplayTags::Event_Attack_TriggerLight, nullptr, false, true);
        Self->ChainInputTask->EventReceived.AddDynamic(Self, &UUNSLightAttackAbility::OnChainInputReceived);
        Self->ChainInputTask->ReadyForActivation();

        // Same lifetime/reentrancy reasoning — a hold past the chain ability's escalate threshold.
        Self->EscalationTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
            Self, UNSGameplayTags::Event_Attack_Escalate, nullptr, false, true);
        Self->EscalationTask->EventReceived.AddDynamic(Self, &UUNSLightAttackAbility::OnEscalationRequested);
        Self->EscalationTask->ReadyForActivation();
    });

    ExecuteComboStep(0);
}

void UUNSLightAttackAbility::OnChainInputReceived(FGameplayEventData Payload)
{
    if (!bComboActive)
    {
        return;
    }

    const int32 NextStep = CurrentStep + 1;
    if (!LightAttackData->Steps.IsValidIndex(NextStep)) return;

    // Never advances immediately — a press only sets the buffer flag. The next step always starts
    // at the fixed ComboAdvanceTimer callback below, not at press time, so combo-continuation timing
    // stays consistent regardless of exactly when within the buffer window the player pressed.
    // Presses before the buffer opens (bInComboInputWindow still false) are dropped, not buffered.
    if (bInComboInputWindow)
    {
        bInputBuffered = true;
    }
}

void UUNSLightAttackAbility::OnEscalationRequested(FGameplayEventData Payload)
{
    if (!bComboActive)
    {
        return;
    }

    // Clean teardown of whatever step is currently in-flight — honored from any step of the combo,
    // not just the first, matching the existing per-step NotifyAttackResolved(Open, ...) design.
    CancelHitWindowTasks();

    if (IsValid(HitDetector))
    {
        HitDetector->EndSwing();
        HitDetector->OnMeleeHit.RemoveDynamic(this, &UUNSLightAttackAbility::OnHitDetected);
    }

    GetWorld()->GetTimerManager().ClearTimer(ComboInputWindowTimer);
    GetWorld()->GetTimerManager().ClearTimer(ComboAdvanceTimer);
    GetWorld()->GetTimerManager().ClearTimer(StepEndTimer);
    GetWorld()->GetTimerManager().ClearTimer(DashCancelTimer);

    // Cosmetic-stop guard, same pattern as HandleRecoveryCancel — this montage stop must not be
    // treated as a genuine external interruption by OnMontageInterrupted/OnMontageCancelled.
    bEndingRecoveryEarly = true;
    StopAbilityMontage();

    ClearAttackingState();

    bComboActive = false;
    bInputBuffered = false;
    bInComboInputWindow = false;

    if (ChainInputTask)
    {
        ChainInputTask->EndTask();
        ChainInputTask = nullptr;
    }

    // A genuine interruption of the combo — not FinishStep's normal advance-or-reset resolution.
    EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, true);
}

void UUNSLightAttackAbility::ExecuteComboStep(int32 StepIndex)
{
    if (!IsValid(LightAttackData) || !LightAttackData->Steps.IsValidIndex(StepIndex))
    {
        return;
    }
    
    const FNSAttackStep& Step = LightAttackData->Steps[StepIndex];
    bInputBuffered = false;
    bInComboInputWindow = false;
    bStepFinished = false;

    // Montage always plays regardless of weapon type
    PlayAbilityMontage(Step.AttackMontage);

    UAbilitySystemComponent* ASC = CachedActorInfo->AbilitySystemComponent.Get();
    if (!ASC->HasMatchingGameplayTag(UNSGameplayTags::State_Attacking))
    {
        ASC->AddLooseGameplayTag(UNSGameplayTags::State_Attacking);

        if (!AttackingMovementEffectHandle.IsValid() && IsValid(AttackingMovementEffect))
        {
            const FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
            const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(AttackingMovementEffect, 1.f, Context);
            AttackingMovementEffectHandle = ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
        }
    }
    
    // Damage window is driven by AnimNotifyState_HitWindow on the montage:
    // Begin fires ExecuteStepAction, End fires OnStepActionWindowClosed.
    CancelHitWindowTasks();

    HitWindowBeginTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
        this,
        UNSGameplayTags::Event_Ability_HitWindow_Begin,
        nullptr,
        false,
        true);
    HitWindowBeginTask->EventReceived.AddDynamic(this, &UUNSLightAttackAbility::OnHitWindowBegin);
    HitWindowBeginTask->ReadyForActivation();

    HitWindowEndTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
        this,
        UNSGameplayTags::Event_Ability_HitWindow_End,
        nullptr,
        false,
        true);
    HitWindowEndTask->EventReceived.AddDynamic(this, &UUNSLightAttackAbility::OnHitWindowEnd);
    HitWindowEndTask->ReadyForActivation();

    // Buffer opens here — presses before this are dropped (OnChainInputReceived), presses after
    // are captured but never advance immediately; only ComboAdvanceTimer below actually starts the
    // next step, always at the same fixed frame regardless of exact press timing.
    GetWorld()->GetTimerManager().SetTimer(ComboInputWindowTimer, [this]()
    {
        bInComboInputWindow = true;
    },
    Step.ComboInputWindowStart, false);

    GetWorld()->GetTimerManager().SetTimer(ComboAdvanceTimer, [this]()
    {
        if (bInputBuffered)
        {
            if (const int32 Next = CurrentStep + 1;
                LightAttackData && LightAttackData->Steps.IsValidIndex(Next))
            {
                CurrentStep = Next;
                ExecuteComboStep(CurrentStep);
            }
        }
    },
    Step.ComboAdvanceTime, false);

    const float MontageLength = IsValid(Step.AttackMontage) ? Step.AttackMontage->GetPlayLength() : 0.f;

    // Tell the shared chain arbiter a Light hit just committed — a hold instead of a tap during
    // this window now hands off to Charged Light/Heavy instead of forcing the next combo step.
    if (UUNSAbilitySystemComponent* ChainASC = Cast<UUNSAbilitySystemComponent>(CachedActorInfo->AbilitySystemComponent.Get()))
    {
        const float ChainWindow = MontageLength + (LightAttackData ? LightAttackData->ComboResetDelay : 0.5f);
        ChainASC->NotifyAttackResolved(EUNSAttackChainState::Open, ChainWindow);
    }

    // Resolves the step (advance-if-buffered else reset) at its true natural length — always,
    // regardless of whether/when the montage gets cosmetically force-stopped early below. This is
    // what actually closes the combo input window; HandleRecoveryCancel/DashCancelTimer must never
    // shrink it.
    GetWorld()->GetTimerManager().ClearTimer(StepEndTimer);
    GetWorld()->GetTimerManager().SetTimer(StepEndTimer, this, &UUNSLightAttackAbility::FinishStep, MontageLength, false);

    // Force the mesh to actually blend out of the recovery pose slightly before the recovery
    // animation fully finishes — cosmetic only, doesn't affect combo timing (see StepEndTimer above).
    GetWorld()->GetTimerManager().ClearTimer(DashCancelTimer);
    const float DashCancelDelay = FMath::Max(MontageLength - DashCancelLeadTime, 0.f);
    GetWorld()->GetTimerManager().SetTimer(DashCancelTimer, this, &UUNSLightAttackAbility::HandleRecoveryCancel, DashCancelDelay, false);
}

void UUNSLightAttackAbility::OnMontageCompleted()
{
    // Safety net — StepEndTimer normally resolves the step at this same natural-length point;
    // bStepFinished guards against doing it twice if both happen to fire.
    FinishStep();
}

void UUNSLightAttackAbility::FinishStep()
{
    if (bStepFinished)
    {
        return;
    }
    bStepFinished = true;

    ClearAttackingState();

    // The step's natural duration has elapsed — the input window closes with it. A press that
    // landed during [ComboInputWindowStart, montage end] but hasn't been consumed yet (the buffer
    // was set, but the window-open timer callback didn't get to it this frame) still gets
    // honored; anything after this point is too late and the combo resets immediately, with no
    // post-animation grace period.
    bInComboInputWindow = false;

    if (bInputBuffered)
    {
        if (const int32 NextStep = CurrentStep + 1;
            LightAttackData && LightAttackData->Steps.IsValidIndex(NextStep))
        {
            CurrentStep = NextStep;
            ExecuteComboStep(CurrentStep);
            return;
        }
    }

    ResetCombo();
}

void UUNSLightAttackAbility::ClearAttackingState()
{
    UAbilitySystemComponent* ASC = CachedActorInfo ? CachedActorInfo->AbilitySystemComponent.Get() : nullptr;
    if (!IsValid(ASC))
    {
        return;
    }

    if (ASC->HasMatchingGameplayTag(UNSGameplayTags::State_Attacking))
    {
        ASC->RemoveLooseGameplayTag(UNSGameplayTags::State_Attacking);
    }

    if (AttackingMovementEffectHandle.IsValid())
    {
        ASC->RemoveActiveGameplayEffect(AttackingMovementEffectHandle);
        AttackingMovementEffectHandle = FActiveGameplayEffectHandle();
    }
}

void UUNSLightAttackAbility::HandleRecoveryCancel()
{
    ClearAttackingState();

    // Cosmetic only — must not resolve the step. StepEndTimer (armed in ExecuteComboStep for the
    // step's true natural length) is the sole thing that closes the combo window; whichever
    // callback this stop routes through below is swallowed as a no-op.
    bEndingRecoveryEarly = true;
    StopAbilityMontage();
}

void UUNSLightAttackAbility::OnMontageCancelled()
{
    bEndingRecoveryEarly = false;
}

void UUNSLightAttackAbility::OnMontageInterrupted()
{
    if (bEndingRecoveryEarly)
    {
        bEndingRecoveryEarly = false;
        return;
    }

    // A genuine external interruption (e.g. HitReact cancelling this ability mid-swing) — hard
    // reset, not the deferred/buffered resolution FinishStep does for a normal step end.
    ResetCombo();
}

void UUNSLightAttackAbility::ExecuteStepAction(
    const FNSAttackStep& Step, int32 StepIndex, float /*WindowDuration*/)
{
    if (Step.ProjectileClass)
    {
        if (!HasAuthority(&CachedActivationInfo))
        {
            return;
        }

        AActor* Avatar = GetAvatarActorFromActorInfo();
        if (!IsValid(Avatar))
        {
            return;
        }

        FVector BaseDir = Avatar->GetActorForwardVector();
        BaseDir.Z = 0.0f;
        BaseDir.Normalize();

        for (FTimerHandle& Handle : ProjectileSpawnTimers)
        {
            GetWorld()->GetTimerManager().ClearTimer(Handle);
        }
        ProjectileSpawnTimers.Empty();

        // Index 0 always fires instantly; subsequent indices are staggered
        SpawnProjectileAtIndex(Step, 0, BaseDir);

        for (int32 i = 1; i < Step.ProjectileCount; i++)
        {
            const float Delay = Step.ProjectileSpawnInterval * i;
            const int32 CapturedIndex = i;
            const float CapturedForce = Step.ImpactForce;
            const float CapturedSpread = Step.ProjectileArcSpread;
            const int32 CapturedCount = Step.ProjectileCount;
            const TSubclassOf<UGameplayEffect> CapturedDamage = Step.DamageEffect;
            const TSubclassOf<AUNSBaseProjectile> CapturedClass = Step.ProjectileClass;

            FTimerHandle SpawnTimer;
            GetWorld()->GetTimerManager().SetTimer(SpawnTimer,
                [this, CapturedIndex, BaseDir, CapturedForce, CapturedSpread, CapturedCount, CapturedDamage, CapturedClass]()
                {
                    AActor* Av = GetAvatarActorFromActorInfo();
                    if (!IsValid(Av) || !CapturedClass)
                    {
                        return;
                    }

                    FNSAttackStep BurstStep;
                    BurstStep.ProjectileClass = CapturedClass;
                    BurstStep.ImpactForce = CapturedForce;
                    BurstStep.ProjectileArcSpread = CapturedSpread;
                    BurstStep.ProjectileCount = CapturedCount;
                    BurstStep.DamageEffect = CapturedDamage;

                    SpawnProjectileAtIndex(BurstStep, CapturedIndex, BaseDir);
                },
                Delay,
                false
            );

            ProjectileSpawnTimers.Add(SpawnTimer);
        }
    }

    // A step with no projectile always melee-sweeps; a step with a projectile only additionally
    // sweeps if bAlsoMeleeSwing opted in (e.g. a sword swing with a spell-infused aftershock).
    if (!Step.ProjectileClass || Step.bAlsoMeleeSwing)
    {
        if (!IsValid(HitDetector))
        {
            return;
        }

        const FVector Direction = GetAvatarActorFromActorInfo()->GetActorForwardVector();
        HitDetector->PerformInstantSwing(Direction, Step.SwingArcDegrees, Step.SwingRadius, Step.ImpactForce, Step.ActiveHitTags);
    }
}

void UUNSLightAttackAbility::OnStepActionWindowClosed()
{
    if (IsValid(HitDetector))
    {
        HitDetector->EndSwing();
    }
}

void UUNSLightAttackAbility::OnHitWindowBegin(FGameplayEventData Payload)
{
    if (!IsValid(LightAttackData) || !LightAttackData->Steps.IsValidIndex(CurrentStep))
    {
        return;
    }

    ExecuteStepAction(LightAttackData->Steps[CurrentStep], CurrentStep, Payload.EventMagnitude);
}

void UUNSLightAttackAbility::OnHitWindowEnd(FGameplayEventData Payload)
{
    OnStepActionWindowClosed();
}

void UUNSLightAttackAbility::CancelHitWindowTasks()
{
    if (HitWindowBeginTask)
    {
        HitWindowBeginTask->EndTask();
        HitWindowBeginTask = nullptr;
    }
    if (HitWindowEndTask)
    {
        HitWindowEndTask->EndTask();
        HitWindowEndTask = nullptr;
    }
}

void UUNSLightAttackAbility::OnHitDetected(AActor* HitActor, FHitResult HitResult)
{
    if (!IsValid(HitActor) || !IsValid(LightAttackData) || !LightAttackData->Steps.IsValidIndex(CurrentStep))
    {
        return;
    }
    
    const FNSAttackStep& Step = LightAttackData->Steps[CurrentStep];

    UAbilitySystemComponent* Instigator = GetAbilitySystemComponentFromActorInfo();

    const FVector AimDir = bUseAimDirectionForImpact
        ? GetAvatarActorFromActorInfo()->GetActorForwardVector()
        : FVector::ZeroVector;

    UUNSCombatLibrary::RouteHit(
        HitActor,
        HitResult,
        Step.ImpactForce,
        GetAvatarActorFromActorInfo(),
        Step.DamageEffect,
        Instigator,
        AimDir
    );
}

void UUNSLightAttackAbility::SpawnProjectileAtIndex(const FNSAttackStep& Step, int32 ProjectileIndex, FVector BaseDirection)
{
    AActor* Avatar = GetAvatarActorFromActorInfo();
    if (!IsValid(Avatar) || !Step.ProjectileClass)
    {
        return;
    }

    const float TotalArc = Step.ProjectileArcSpread * (Step.ProjectileCount - 1);
    const float StartAngle = -TotalArc * 0.5f;
    const float AngleOffset = (Step.ProjectileCount > 1) ? StartAngle + (Step.ProjectileArcSpread * ProjectileIndex) : 0.0f;

    const FVector SpawnDir = BaseDirection.RotateAngleAxis(AngleOffset, FVector::UpVector);
    const FVector SpawnLocation = Avatar->GetActorLocation() + (SpawnDir * SpawnOffset);

    FActorSpawnParameters Params;
    Params.Instigator = Cast<APawn>(Avatar);
    Params.Owner = Avatar;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AUNSBaseProjectile* Projectile = GetWorld()->SpawnActor<AUNSBaseProjectile>(
        Step.ProjectileClass,
        SpawnLocation,
        SpawnDir.Rotation(),
        Params
    );

    if (IsValid(Projectile))
    {
        Projectile->Init(
            Cast<AController>(Avatar->GetInstigatorController()),
            Step.DamageEffect,
            Step.ImpactForce
        );
    }
}

void UUNSLightAttackAbility::ResetCombo()
{
    CurrentStep = 0;
    bInputBuffered = false;
    bInComboInputWindow = false;
    bComboActive = false;

    EndAbility(CachedHandle, CachedActorInfo, CachedActivationInfo, true, false);
}

void UUNSLightAttackAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
    const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
    ClearAttackingState();

    if (IsValid(HitDetector))
    {
        HitDetector->EndSwing();
        HitDetector->OnMeleeHit.RemoveDynamic(
            this, &UUNSLightAttackAbility::OnHitDetected);
    }

    for (FTimerHandle& SpawnTimer : ProjectileSpawnTimers)
    {
        GetWorld()->GetTimerManager().ClearTimer(SpawnTimer);
    }
    ProjectileSpawnTimers.Empty();

    CancelHitWindowTasks();

    if (ChainInputTask)
    {
        ChainInputTask->EndTask();
        ChainInputTask = nullptr;
    }
    if (EscalationTask)
    {
        EscalationTask->EndTask();
        EscalationTask = nullptr;
    }

    GetWorld()->GetTimerManager().ClearTimer(ComboInputWindowTimer);
    GetWorld()->GetTimerManager().ClearTimer(ComboAdvanceTimer);
    GetWorld()->GetTimerManager().ClearTimer(StepEndTimer);
    GetWorld()->GetTimerManager().ClearTimer(DashCancelTimer);
    bStepFinished = true;

    // Base handles StopAbilityMontage automatically in EndAbility
    Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

