#include "Bullet.h"

#include "LevelManager.h"
#include "ObjectPool/ObjectPoolSubsystem.h"

ABullet::ABullet()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false; // 발사 전엔 틱을 꺼둠 (최적화)
}

void ABullet::OnPulledFromPool_Implementation()
{
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	ElapsedTime = 0.0f;
	bIsMoving = false;
}

void ABullet::OnPushedToPool_Implementation()
{
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	SetActorTickEnabled(false);
	bIsMoving = false;
}

void ABullet::Launch(const FProjectileParams& Params)
{
	// 1. 초기 상태 설정
	SetActorLocation(Params.StartLocation);
	SetActorRotation(Params.ForwardVector.Rotation());

	// 2. 변수 초기화
	ForwardVector = Params.ForwardVector;
	MoveSpeed = 1000.f; // 실제로는 스탯 시스템에서 받아옴
	ElapsedTime = 0.0f;
    
	// 기본 타겟 시간은 최대 사거리 기반
	TargetDuration = (MoveSpeed > 0.f) ? (Params.Range / MoveSpeed) : 1.0f;

	// 3. [최적화] 발사 시점 단일 레이캐스트로 충돌 예측
	FHitResult HitResult;
	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(BulletTrace), true, GetOwner());

	float ZOffset = ULevelManager::GetGlobalZOffset();
	FVector TraceStart = Params.StartLocation;
	FVector TraceEnd = Params.StartLocation + (ForwardVector * Params.Range);
	

	TraceStart.Z = ZOffset;
	TraceEnd.Z = ZOffset;
	
	//if (GetWorld()->LineTraceSingleByChannel(HitResult, Params.StartLocation, TraceEnd, ECC_Pawn, TraceParams))
	if (GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Pawn, TraceParams))
	{
		// 충돌 지점이 사거리보다 짧다면, 그 지점에 맞춰 생존 시간(TargetDuration)을 단축
		float Dist = FVector::Dist(TraceStart, HitResult.Location);
		TargetDuration = Dist / MoveSpeed;
	}

	// 4. 활성화
	bIsMoving = true;
	SetActorTickEnabled(true);
	SetActorHiddenInGame(false);
}

void ABullet::Stop()
{
	bIsMoving = false;
	// 자신을 다시 풀로 반납
	if (UObjectPool* Pool = GetWorld()->GetSubsystem<UObjectPool>())
		Pool->Push(this);
}

void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	Move(DeltaTime);
}

void ABullet::Move(float DeltaTime)
{
	if (!bIsMoving) return;

	ElapsedTime += DeltaTime;

	// 1. 증분 이동 수행 (Start/Target 변수 없이 현재 위치 기반 이동)
	// 위치 = 현재 위치 + (방향 * 속도 * 시간)
	FVector NewLocation = GetActorLocation() + (ForwardVector * MoveSpeed * DeltaTime);
	SetActorLocation(NewLocation, false); // 이미 충돌 예측을 했으므로 Sweep은 끎 (성능 최적화)

	// 2. 종료 조건 체크
	if (ElapsedTime >= TargetDuration)
		Arrive();
}

void ABullet::Arrive()
{
	//TODO 도착시 실행될 함수 받아오기
	//TODO 트레일 파티클이 제거될때까지 기다리기
	bIsMoving = false;
	Stop();
	
	UE_LOG(LogTemp, Log, TEXT("Bullet Arrived at Target!"));
}
