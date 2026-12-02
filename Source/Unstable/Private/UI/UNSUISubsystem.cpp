// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/UNSUISubsystem.h"

#include "CommonActivatableWidget.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/PlayerController.h"
#include "UNSGameplayTags.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

void UUNSUISubsystem::RegisterLayer(FGameplayTag LayerTag, UCommonActivatableWidgetStack* Stack)
{
	if (!LayerTag.IsValid() || !IsValid(Stack))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] LayerTag or Stack is not valid"), *FString(__FUNCTION__));
		return;
	}

	LayerStacks.Add(LayerTag, Stack);
}

UCommonActivatableWidget* UUNSUISubsystem::PushWidgetToLayer_Internal(FGameplayTag LayerTag, TSubclassOf<UCommonActivatableWidget> WidgetClass)
{
	if (!WidgetClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] WidgetClass is not valid"), *FString(__FUNCTION__));
		return nullptr;
	}

	UCommonActivatableWidgetStack* Stack = LayerStacks.FindRef(LayerTag);
	if (!IsValid(Stack))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] No stack registered for layer '%s'"), *FString(__FUNCTION__), *LayerTag.ToString());
		return nullptr;
	}

	UCommonActivatableWidget* NewWidget = Stack->AddWidget<UCommonActivatableWidget>(WidgetClass);
	BindInputCapture(LayerTag, NewWidget);
	return NewWidget;
}

void UUNSUISubsystem::BindInputCapture(FGameplayTag LayerTag, UCommonActivatableWidget* Widget)
{
	if (!IsValid(Widget))
	{
		return;
	}

	if (LayerTag != UNSGameplayTags::UI_Layer_Menu && LayerTag != UNSGameplayTags::UI_Layer_Modal)
	{
		return;
	}

	Widget->OnActivated().AddUObject(this, &UUNSUISubsystem::HandleCapturingWidgetActivated, TWeakObjectPtr<UCommonActivatableWidget>(Widget));
	Widget->OnDeactivated().AddUObject(this, &UUNSUISubsystem::HandleCapturingWidgetDeactivated, TWeakObjectPtr<UCommonActivatableWidget>(Widget));
}

void UUNSUISubsystem::HandleCapturingWidgetActivated(TWeakObjectPtr<UCommonActivatableWidget> Widget)
{
	++InputCapturingWidgetCount;
	UE_LOG(LogTemp, Log, TEXT("[%s] '%s' activated (capturing widgets now: %d)"), *FString(__FUNCTION__), *GetNameSafe(Widget.Get()), InputCapturingWidgetCount);
	UpdateInputMode();
}

void UUNSUISubsystem::HandleCapturingWidgetDeactivated(TWeakObjectPtr<UCommonActivatableWidget> Widget)
{
	InputCapturingWidgetCount = FMath::Max(0, InputCapturingWidgetCount - 1);
	UE_LOG(LogTemp, Log, TEXT("[%s] '%s' deactivated (capturing widgets now: %d)"), *FString(__FUNCTION__), *GetNameSafe(Widget.Get()), InputCapturingWidgetCount);
	UpdateInputMode();
}

void UUNSUISubsystem::UpdateInputMode()
{
	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	APlayerController* PC = LocalPlayer ? LocalPlayer->GetPlayerController(GetWorld()) : nullptr;
	if (!IsValid(PC))
	{
		return;
	}

	if (InputCapturingWidgetCount > 0)
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		InputMode.SetHideCursorDuringCapture(false);
		PC->SetInputMode(InputMode);
		PC->SetShowMouseCursor(true);

		UE_LOG(LogTemp, Log, TEXT("[%s] Input mode -> GameAndUI (capturing widgets: %d)"), *FString(__FUNCTION__), InputCapturingWidgetCount);
	}
	else
	{
		PC->SetInputMode(FInputModeGameOnly());
		PC->SetShowMouseCursor(false);

		UE_LOG(LogTemp, Log, TEXT("[%s] Input mode -> GameOnly (capturing widgets: %d)"), *FString(__FUNCTION__), InputCapturingWidgetCount);
	}
}

UCommonActivatableWidget* UUNSUISubsystem::BP_PushWidgetToLayer(FGameplayTag LayerTag, TSubclassOf<UCommonActivatableWidget> WidgetClass)
{
	return PushWidgetToLayer_Internal(LayerTag, WidgetClass);
}

void UUNSUISubsystem::PopWidgetFromLayer(FGameplayTag LayerTag)
{
	UCommonActivatableWidgetStack* Stack = LayerStacks.FindRef(LayerTag);
	if (!IsValid(Stack))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] No stack registered for layer '%s'"), *FString(__FUNCTION__), *LayerTag.ToString());
		return;
	}

	if (UCommonActivatableWidget* ActiveWidget = Stack->GetActiveWidget())
	{
		Stack->RemoveWidget(*ActiveWidget);
	}
}

void UUNSUISubsystem::RemoveWidgetFromLayer(FGameplayTag LayerTag, UCommonActivatableWidget* Widget)
{
	if (!IsValid(Widget))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Widget is not valid"), *FString(__FUNCTION__));
		return;
	}

	UCommonActivatableWidgetStack* Stack = LayerStacks.FindRef(LayerTag);
	if (!IsValid(Stack))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] No stack registered for layer '%s'"), *FString(__FUNCTION__), *LayerTag.ToString());
		return;
	}

	Stack->RemoveWidget(*Widget);
}

UCommonActivatableWidget* UUNSUISubsystem::GetActiveWidget(FGameplayTag LayerTag) const
{
	const UCommonActivatableWidgetStack* Stack = LayerStacks.FindRef(LayerTag);
	return IsValid(Stack) ? Stack->GetActiveWidget() : nullptr;
}
