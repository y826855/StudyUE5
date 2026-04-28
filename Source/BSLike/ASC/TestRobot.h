#pragma once

#include "AnimationSharingCharacter.h"
#include "AnimationStates.h"
#include "BSLike/Flock/FlockAgentInterface.h"
#include "TestRobot.generated.h"


UCLASS()
class BSLIKE_API ATestRobot : public AAnimationSharingCharacter, public IFlockAgentInterface
{
	GENERATED_BODY()
public:

	virtual void Tick(float DeltaSeconds) override;

	virtual int32 GetCurrentState() const override;
	virtual void UpdateAnimSharingState(int32 OutState) override;
	virtual void PostInitializeComponents() override;

	// 인터페이스 구현
	virtual float GetNeighborRadius() const override { return NeighborRadius; }
	virtual float GetSeparationDistance() const override { return SeparationDistance; }
	virtual void UpdateFlockVelocity(FVector SteeringForce, float DeltaTime, float MaxSpeed) override;
	
protected:
	ETestSharingState CurrentState = ETestSharingState::Idle;

	UPROPERTY(EditAnywhere, Category = "Flock|AgentSpec")
	float NeighborRadius = 500.f;

	UPROPERTY(EditAnywhere, Category = "Flock|AgentSpec")
	float SeparationDistance = 100.f;

	FVector TargetVelocity;
	FVector CurrentFlockVelocity;
};
