#include "GunBase.h"
#include "ObjectPool/ObjectPoolSubsystem.h"

class UObjectPool;

AGunBase::AGunBase()
{
	// 최적화: 총기 자체는 틱이 필요 없는 경우가 많습니다. (필요 시에만 켬)
	PrimaryActorTick.bCanEverTick = false;

	// 루트 컴포넌트 설정
	RootScene = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));
	SetRootComponent(RootScene);

	// 메쉬 컴포넌트 생성 (틀만 생성)
	GunMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GunMesh"));
	GunMesh->SetupAttachment(RootScene);

	// 최적화: 총기 메쉬는 충돌 처리가 필요 없는 경우가 많으므로 NoCollision 설정
	GunMesh->SetCollisionProfileName(TEXT("NoCollision"));
	GunMesh->SetCastShadow(true); // 연출을 위해 그림자는 켜둠
}

void AGunBase::BeginPlay()
{
	Super::BeginPlay();

	// 1. 객체 풀 서브시스템 가져오기
	if (UObjectPool* PoolSubsystem = GetWorld()->GetSubsystem<UObjectPool>())
	{
		if (BulletClass)
			PoolSubsystem->ReservePool(BulletClass, ReservePoolObjectCount);
	}
}

ABullet* AGunBase::SpawnBulletFromPool()
{
	if (!BulletClass) return nullptr;

	UObjectPool* PoolSubsystem = GetWorld()->GetSubsystem<UObjectPool>();
	if (!PoolSubsystem) return nullptr;

	AActor* OutActor = nullptr;
	// 라이브러리의 Pull 함수: 성공하면 true 반환 및 OutActor에 할당
	if (PoolSubsystem->Pull(BulletClass, OutActor))
	{
		return Cast<ABullet>(OutActor);
	}

	return nullptr;
}

FProjectileParams AGunBase::MakeBulletDataParams() const
{
	FProjectileParams OutParams;
	OutParams.StartLocation = GunMesh->GetSocketLocation(MuzzleSocketName);
	OutParams.ForwardVector = GetActorForwardVector();
	OutParams.Range = 2000.f;

	//TODO Hit 콜백 여기서 

	return OutParams;
}

void AGunBase::Fire()
{
	if (!bCanFire) return;
	
	UObjectPool* PoolSubsystem = GetWorld()->GetSubsystem<UObjectPool>();
	if (!PoolSubsystem) return;

	AActor* SpawnedActor = nullptr;
	// Pull 함수로 총알을 빌려옴
	if (!PoolSubsystem->Pull(BulletClass, SpawnedActor))
		return;
	
	if (ABullet* Bullet = Cast<ABullet>(SpawnedActor))
	{
		Bullet->Launch(MakeBulletDataParams());
		FireDelay();
	}
}

void AGunBase::FireDelay()
{
	bCanFire = false;

	// 월드 타이머 매니저를 사용하여 비동기적으로 1초(또는 지정된 시간) 뒤에 ResetFire 호출
	GetWorldTimerManager().SetTimer(
		FireTimerHandle, 
		this, 
		&AGunBase::ResetFire, 
		FireRate, 
		false // 반복하지 않음
	);
}

void AGunBase::ResetFire()
{
	bCanFire = true;
}

void AGunBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UObjectPool* PoolSubsystem = GetWorld()->GetSubsystem<UObjectPool>())
	{
		if (BulletClass)
			PoolSubsystem->ClearPool(BulletClass);
	}
	
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
	Super::EndPlay(EndPlayReason);
}