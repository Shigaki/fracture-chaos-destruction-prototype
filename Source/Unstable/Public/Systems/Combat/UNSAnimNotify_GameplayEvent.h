// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "GameplayTagContainer.h"
#include "UNSAnimNotify_GameplayEvent.generated.h"

/**
 * One-shot anim notify that sends a gameplay event to the mesh's owning actor.
 * Use for instant ability moments — slam impact, projectile release, throw — where
 * a damage window is unnecessary. For windowed damage use UUNSAnimNotifyState_HitWindow.
 *
 * Set EventTag per-instance on the notify in the montage editor. When multiple
 * abilities on the same actor listen for ability events, give each its own tag
 * (e.g. Event.Ability.Slam.Impact, Event.Ability.Throw.Release) to avoid cross-talk.
 */
UCLASS(meta = (DisplayName = "Gameplay Event"))
class UNSTABLE_API UUNSAnimNotify_GameplayEvent : public UAnimNotify
{
	GENERATED_BODY()

	public:
		virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

	protected:
		UPROPERTY(EditAnywhere, Category = "Gameplay Event")
		FGameplayTag EventTag;
};
