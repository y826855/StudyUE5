#include "TestRobot.h"

#include "GameManager.h"
#include "BSLike/Flock/FlockManager.h"

void ATestRobot::UpdateAnimSharingState(int32 OutState)
{
	Super::UpdateAnimSharingState(OutState);
	OutState = 0;
	UE_LOG(LogTemp, Log, TEXT("%s Registered to Animation Sharing Manager"), *GetName());
}

void ATestRobot::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (GetVelocity().Size() > 0)
		CurrentState = ETestSharingState::Run;
	else
		CurrentState = ETestSharingState::Idle;
}

int32 ATestRobot::GetCurrentState() const
{
	return static_cast<uint8>(CurrentState);
}

void ATestRobot::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (auto Manager = UGameManager::Get(GetWorld()))
	{
		Manager->FlockManager->RegisterRobot(this);
	}
}

void ATestRobot::UpdateFlockVelocity(FVector SteeringForce, float DeltaTime, float MaxSpeed)
{
	// 1. 힘을 속도에 더함 (가속도 적용)
	// SteeringForce는 이미 ClampedMaxSize(MaxForce) 처리가 되어 넘어옵니다.
	CurrentFlockVelocity += SteeringForce * DeltaTime;

	// 2. 속도 제한 (Data Asset의 MaxSpeed 기준)
	if (CurrentFlockVelocity.Size() > MaxSpeed)
	{
		CurrentFlockVelocity = CurrentFlockVelocity.GetSafeNormal() * MaxSpeed;
	}

	// 3. 실제 위치 이동 (XY 평면)
	if (CurrentFlockVelocity.Size() > 0.1f)
	{
		FVector NewLocation = GetActorLocation() + (CurrentFlockVelocity * DeltaTime);
        
		// 지면 높이 유지를 위해 Z값은 현재 위치 유지 (또는 라인 트레이스 결과값)
		NewLocation.Z = GetActorLocation().Z;

		// 4. 회전 처리 (가고자 하는 방향을 부드럽게 바라봄)
		FRotator TargetRotation = CurrentFlockVelocity.Rotation();
		TargetRotation.Pitch = 0.f;
		TargetRotation.Roll = 0.f;
        
		// RInterpTo를 써서 회전을 부드럽게 하면 더 자연스럽습니다.
		FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, 5.0f);

		SetActorLocationAndRotation(NewLocation, NewRotation);
	}
	else
	{
		// 속도가 거의 없으면 정지
		CurrentFlockVelocity = FVector::ZeroVector;
	}
}
