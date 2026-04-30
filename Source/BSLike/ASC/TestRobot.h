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
	
	ATestRobot();
	
	virtual void Tick(float DeltaSeconds) override;

	virtual int32 GetCurrentState() const override;
	virtual void UpdateAnimSharingState(int32 OutState) override;
	virtual void PostInitializeComponents() override;

	// 인터페이스 구현
	virtual float GetNeighborRadius() const override { return NeighborRadius; }
	virtual float GetSeparationDistance() const override { return SeparationDistance; }
	virtual void UpdateFlockVelocity(FVector SteeringForce, float DeltaTime, float MaxSpeed) override;


protected:
	
	// 1. 루트 컴포넌트 (Z축 고정의 기준점)
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> RootScene;

	// 2. 환경/벽 충돌용 (Block 전용)
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class USphereComponent> WallCollision;

	// 3. 피격 판정용 (Overlap 전용)
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<class USphereComponent> HitboxCollision;
	
	UPROPERTY(VisibleAnywhere, Category = "Visual")
	TObjectPtr<class USkeletalMeshComponent> MeshComponent;

	UPROPERTY(EditAnywhere, Category = "Flock|AgentSpec")
	float NeighborRadius = 500.f;

	UPROPERTY(EditAnywhere, Category = "Flock|AgentSpec")
	float SeparationDistance = 100.f;

//---	
	ETestSharingState CurrentState = ETestSharingState::Idle;

	FVector TargetVelocity;
	FVector CurrentFlockVelocity;
};
