// BoidFragment.h
#pragma once
#include "MassEntityTypes.h"
#include "BoidFragment.generated.h"

// 속도 Fragment
USTRUCT()
struct FBoidVelocityFragment : public FMassFragment
{
	GENERATED_BODY()
    
	FVector Velocity = FVector::ZeroVector;
};

USTRUCT()
struct FBoidSteeringFragment : public FMassFragment
{
	GENERATED_BODY()

	FVector Separation = FVector::ZeroVector;
	FVector Alignment  = FVector::ZeroVector;
	FVector Cohesion   = FVector::ZeroVector;
};

// Boids 설정값 Fragment
USTRUCT()
struct FBoidParameterFragment : public FMassFragment
{
	GENERATED_BODY()

	// 인식 반경
	UPROPERTY(EditAnywhere)
	float PerceptionRadius = 200.f;

	// 각 규칙 가중치
	UPROPERTY(EditAnywhere)
	float SeparationWeight = 1.5f;

	UPROPERTY(EditAnywhere)
	float AlignmentWeight = 1.0f;

	UPROPERTY(EditAnywhere)
	float CohesionWeight = 1.0f;

	// 최대 속도
	UPROPERTY(EditAnywhere)
	float MaxSpeed = 300.f;
};