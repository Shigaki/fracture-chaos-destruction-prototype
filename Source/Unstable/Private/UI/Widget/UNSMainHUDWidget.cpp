// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widget/UNSMainHUDWidget.h"

#include "AbilitySystemComponent.h"
#include "Characters/UNSPlayerCharacter.h"
#include "Systems/AbilitySystem/UNSAttributeSet.h"
#include "UNSGameplayTags.h"

UUNSMainHUDWidget::UUNSMainHUDWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	WatchedCooldownTag = UNSGameplayTags::Cooldown_Attack_Light;
}

void UUNSMainHUDWidget::NativeConstruct()
{
	// Must exist before Super::NativeConstruct() runs: that's what triggers the MVVM view
	// extension to resolve the "Property Path" viewmodel binding by reading this property.
	// Creating it afterward means MVVM always evaluates a null HUDViewModel and the binding
	// never gets re-resolved later (same bug found in UUNSLobbyWidget/UUNSSessionMenuWidget).
	if (!IsValid(HUDViewModel))
	{
		HUDViewModel = NewObject<UUNSHUDViewModel>(this);
	}

	Super::NativeConstruct();

	if (AUNSGameState* GS = GetWorld() ? GetWorld()->GetGameState<AUNSGameState>() : nullptr)
	{
		GS->OnMatchStateChanged.AddDynamic(this, &UUNSMainHUDWidget::HandleMatchStateChanged);

		// Push the current state immediately so a widget created after the match already
		// started (e.g. late join) isn't stuck showing WaitingToStart UI.
		HandleMatchStateChanged(GS->GetMatchState());
	}
}

void UUNSMainHUDWidget::NativeDestruct()
{
	UnbindCurrentASC();

	if (AUNSGameState* GS = GetWorld() ? GetWorld()->GetGameState<AUNSGameState>() : nullptr)
	{
		GS->OnMatchStateChanged.RemoveDynamic(this, &UUNSMainHUDWidget::HandleMatchStateChanged);
	}

	Super::NativeDestruct();
}

void UUNSMainHUDWidget::InitializeForPawn(AUNSPlayerCharacter* Pawn)
{
	UnbindCurrentASC();

	if (!IsValid(Pawn))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Pawn is not valid"), *FString(__FUNCTION__));
		return;
	}

	UAbilitySystemComponent* ASC = Pawn->GetAbilitySystemComponent();
	if (!IsValid(ASC))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] AbilitySystemComponent is not valid"), *FString(__FUNCTION__));
		return;
	}

	BoundASC = ASC;

	HealthChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UUNSAttributeSet::GetHealthAttribute())
		.AddUObject(this, &UUNSMainHUDWidget::HandleHealthChanged);
	MaxHealthChangedHandle = ASC->GetGameplayAttributeValueChangeDelegate(UUNSAttributeSet::GetMaxHealthAttribute())
		.AddUObject(this, &UUNSMainHUDWidget::HandleMaxHealthChanged);

	// Push current values immediately so the bar isn't empty until the next attribute change
	const float CurrentHealth = ASC->GetNumericAttribute(UUNSAttributeSet::GetHealthAttribute());
	const float CurrentMaxHealth = ASC->GetNumericAttribute(UUNSAttributeSet::GetMaxHealthAttribute());
	if (IsValid(HUDViewModel))
	{
		HUDViewModel->UpdateHealth(CurrentHealth, CurrentMaxHealth);
	}

	GetWorld()->GetTimerManager().SetTimer(
		CooldownPollTimer, this, &UUNSMainHUDWidget::PollCooldown, CooldownPollInterval, true);
}

void UUNSMainHUDWidget::UnbindCurrentASC()
{
	if (IsValid(BoundASC))
	{
		BoundASC->GetGameplayAttributeValueChangeDelegate(UUNSAttributeSet::GetHealthAttribute()).Remove(HealthChangedHandle);
		BoundASC->GetGameplayAttributeValueChangeDelegate(UUNSAttributeSet::GetMaxHealthAttribute()).Remove(MaxHealthChangedHandle);
		BoundASC = nullptr;
	}

	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(CooldownPollTimer);
	}
}

void UUNSMainHUDWidget::HandleHealthChanged(const FOnAttributeChangeData& Data)
{
	if (!IsValid(HUDViewModel))
	{
		return;
	}

	const float CurrentMaxHealth = IsValid(BoundASC)
		? BoundASC->GetNumericAttribute(UUNSAttributeSet::GetMaxHealthAttribute())
		: Data.NewValue;

	HUDViewModel->UpdateHealth(Data.NewValue, CurrentMaxHealth);
}

void UUNSMainHUDWidget::HandleMaxHealthChanged(const FOnAttributeChangeData& Data)
{
	if (!IsValid(HUDViewModel))
	{
		return;
	}

	const float CurrentHealth = IsValid(BoundASC)
		? BoundASC->GetNumericAttribute(UUNSAttributeSet::GetHealthAttribute())
		: 0.f;

	HUDViewModel->UpdateHealth(CurrentHealth, Data.NewValue);
}

void UUNSMainHUDWidget::HandleMatchStateChanged(EUNSMatchState NewState)
{
	if (IsValid(HUDViewModel))
	{
		HUDViewModel->SetMatchState(NewState);
	}
}

void UUNSMainHUDWidget::PollCooldown()
{
	if (!IsValid(BoundASC) || !IsValid(HUDViewModel) || !WatchedCooldownTag.IsValid())
	{
		return;
	}

	const FGameplayEffectQuery Query =
		FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(FGameplayTagContainer(WatchedCooldownTag));

	const TArray<float> TimesRemaining = BoundASC->GetActiveEffectsTimeRemaining(Query);
	const TArray<float> Durations = BoundASC->GetActiveEffectsDuration(Query);

	const float TimeRemaining = TimesRemaining.Num() > 0 ? TimesRemaining[0] : 0.f;
	const float Duration = Durations.Num() > 0 ? Durations[0] : 0.f;

	HUDViewModel->UpdateCooldown(TimeRemaining, Duration);
}
