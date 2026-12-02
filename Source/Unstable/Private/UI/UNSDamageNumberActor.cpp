// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/UNSDamageNumberActor.h"

#include "Components/WidgetComponent.h"
#include "UI/Widget/UNSDamageNumberWidget.h"

AUNSDamageNumberActor::AUNSDamageNumberActor()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;

	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	WidgetComponent->SetWidgetSpace(EWidgetSpace::Screen);
	WidgetComponent->SetDrawSize(FVector2D(200.f, 80.f));
	WidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WidgetComponent->SetHiddenInGame(false);
	SetRootComponent(WidgetComponent);

	InitialLifeSpan = 2.f;
}

void AUNSDamageNumberActor::Init(const float Amount, const EUNSDamageType DamageType)
{
	UUNSDamageNumberWidget* Widget = Cast<UUNSDamageNumberWidget>(WidgetComponent->GetUserWidgetObject());
	if (!IsValid(Widget))
	{
		UE_LOG(LogTemp, Warning, TEXT("[%s] Widget is not valid — assign WBP_DamageNumber to BP_DamageNumberActor"), *FString(__FUNCTION__));
		return;
	}
	Widget->SetDamageInfo(Amount, DamageType);
}
