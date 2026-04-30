#pragma once
#include "BulletData.generated.h"

USTRUCT(BlueprintType)
struct FProjectileParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector StartLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector ForwardVector = FVector::ForwardVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float Range = 2000.0f; //총알 사거리 기본값 2000

	//OnHitCallBack
};