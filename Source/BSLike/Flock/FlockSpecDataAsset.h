// FlockSpecDataAsset.h
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "FlockSpecDataAsset.generated.h"

UCLASS(BlueprintType)
class BSLIKE_API UFlockSpecDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "Flock|Weights")
	float SeparationWeight = 1.5f;

	UPROPERTY(EditAnywhere, Category = "Flock|Weights")
	float AlignmentWeight = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Flock|Weights")
	float CohesionWeight = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Flock|Constraints")
	float MaxSpeed = 400.f;

	UPROPERTY(EditAnywhere, Category = "Flock|Constraints")
	float MaxForce = 50.f;
};