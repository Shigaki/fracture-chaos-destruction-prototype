// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GameplayTagContainer.h"
#include "UNSAnimNotifyState_HitWindow.generated.h"

/**
 * Drop on a montage to drive the damage window from the animation timeline.
 * Sends Event.Ability.HitWindow.Begin to the mesh's owning actor on NotifyBegin,
 * and Event.Ability.HitWindow.End on NotifyEnd.
 *
 * Override the tags per-instance when more than one ability on the same actor
 * listens for hit windows (e.g. combo + charge attack) — otherwise both will
 * react to the same montage. Suggested convention: Event.Ability.<Name>.HitWindow.Begin/End.
 */
UCLASS(meta = (DisplayName = "Hit Window"))
class UNSTABLE_API UUNSAnimNotifyState_HitWindow : public UAnimNotifyState
{
	GENERATED_BODY()

	public:
		UUNSAnimNotifyState_HitWindow();

		virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
		virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

	protected:
		UPROPERTY(EditAnywhere, Category = "Hit Window")
		FGameplayTag BeginEventTag;

		UPROPERTY(EditAnywhere, Category = "Hit Window")
		FGameplayTag EndEventTag;
};
