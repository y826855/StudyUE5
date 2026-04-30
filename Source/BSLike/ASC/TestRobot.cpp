#include "TestRobot.h"

#include "LevelManager.h"
#include "BSLike/Flock/FlockManager.h"
#include "Components/SphereComponent.h"

void ATestRobot::UpdateAnimSharingState(int32 OutState)
{
	Super::UpdateAnimSharingState(OutState);
	UE_LOG(LogTemp, Log, TEXT("%s Registered to Animation Sharing Manager"), *GetName());
}

ATestRobot::ATestRobot()
{
	PrimaryActorTick.bCanEverTick = true;

	auto ZOffset = FVector::UpVector * ULevelManager::GetGlobalZOffset(); 
	
	// 루트 설정
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	RootComponent = RootScene;
	
	// 환경 충돌용 구체 (작게 설정)
	WallCollision = CreateDefaultSubobject<USphereComponent>(TEXT("WallCollision"));
	WallCollision->SetupAttachment(RootScene);
	WallCollision->SetSphereRadius(30.f);
	WallCollision->AddRelativeLocation(ZOffset);
	WallCollision->SetCollisionProfileName(TEXT("Wall")); // 벽과 부딪힘

	// 피격 판정용 구체 (좀 더 크게 설정)
	HitboxCollision = CreateDefaultSubobject<USphereComponent>(TEXT("HitboxCollision"));
	HitboxCollision->SetupAttachment(RootScene);
	HitboxCollision->SetSphereRadius(50.f);
	HitboxCollision->AddRelativeLocation(ZOffset);
    
	// [최적화 핵심] 피격 전용 채널 설정 (불필요한 물리 연산 차단)
	HitboxCollision->SetCollisionProfileName(TEXT("MonsterHit")); 
	HitboxCollision->SetGenerateOverlapEvents(true);

	//메쉬 설정
	MeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkelMesh"));
	MeshComponent->SetupAttachment(RootComponent);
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

	if (auto LM = ULevelManager::Get(this))
	{
		LM->FlockManager->RegisterRobot(this);
	}
}

void ATestRobot::UpdateFlockVelocity(FVector SteeringForce, float DeltaTime, float MaxSpeed)
{
	// 1. 가속도 적용
	CurrentFlockVelocity += SteeringForce * DeltaTime;

	// 2. 속도 제한 (SizeSquared를 사용하여 sqrt 연산 아낌)
	float MaxSpeedSq = FMath::Square(MaxSpeed);
	if (CurrentFlockVelocity.SizeSquared() > MaxSpeedSq)
	{
		CurrentFlockVelocity = CurrentFlockVelocity.GetSafeNormal() * MaxSpeed;
	}

	float CurrentSpeedSq = CurrentFlockVelocity.SizeSquared();

	// 3. 이동 처리 (0.1f 대신 아주 작은 값인 KINDA_SMALL_NUMBER 사용)
	if (CurrentSpeedSq > KINDA_SMALL_NUMBER)
	{
		FVector DeltaMove = CurrentFlockVelocity * DeltaTime;
		FVector CurrentLoc = GetActorLocation();
		FVector NextLocation = CurrentLoc + DeltaMove;
        
		// Z축 고정 (평면 이동 최적화)
		NextLocation.Z = CurrentLoc.Z;

		// 4. 부드러운 회전 (Rotation 변수를 캐싱하여 사용)
		FRotator CurrentRot = GetActorRotation();
		FRotator TargetRotation = CurrentFlockVelocity.ToOrientationRotator(); // Rotation() 보다 약간 더 최적화됨
		TargetRotation.Pitch = 0.f;
		TargetRotation.Roll = 0.f;

		FRotator NewRotation = FMath::RInterpTo(CurrentRot, TargetRotation, DeltaTime, 5.0f);

		// 5. [핵심] Sweep을 활용한 벽 충돌 처리
		// bSweep을 true로 설정하면 이동 경로에 벽(WorldStatic)이 있을 때 멈춥니다.
		FHitResult HitResult;
		SetActorLocationAndRotation(NextLocation, NewRotation, true, &HitResult);

		// 만약 벽에 부딪혔다면 속도를 감쇄시키거나 벽을 타고 흐르는 로직 추가 가능
		//TODO 벽에 부딛혔을때 로직 점검 필요
		if (HitResult.bBlockingHit)
		{
			// 벽에 부딪혔을 때 속도를 반사하거나 0으로 만듦
			CurrentFlockVelocity = FVector::VectorPlaneProject(CurrentFlockVelocity, HitResult.Normal);
		}
	}
	else
	{
		CurrentFlockVelocity = FVector::ZeroVector;
	}
}

/*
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
*/