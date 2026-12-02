#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "UNSEnemyAttackData.generated.h"

class UGameplayEffect;

USTRUCT(BlueprintType)
struct FNSEnemyAttackStep
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UAnimMontage> AttackMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0.0"))
	float HitWindowStart = 0.15f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0.0"))
	float HitWindowEnd = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(ClampMin="0.0", ClampMax="360.0"))
	float SwingArcDegrees = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SwingRadius = 120.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ImpactForce = 800000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> DamageEffect;
};

UCLASS(BlueprintType)
class UNSTABLE_API UNSEnemyAttackData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Attack")
	TArray<FNSEnemyAttackStep> Steps;
};
