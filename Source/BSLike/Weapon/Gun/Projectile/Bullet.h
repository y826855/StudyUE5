#pragma once

#include "CoreMinimal.h"
#include "BulletData.h"
#include "GameFramework/Actor.h"
#include "ObjectPool/ObjectPooledActorInterface.h"
#include "Bullet.generated.h"

UCLASS()
class BSLIKE_API ABullet : public AActor, public IObjectPooledActor
{
	GENERATED_BODY()
// TODO 총알 사라지는 버그 있음 // 총알이 총알을 collision으로 받는듯?
public:
	ABullet();

	// --- Object Pool Interface 구현 ---
	virtual void OnPulledFromPool_Implementation() override; // 풀에서 나올 때
	virtual void OnPushedToPool_Implementation() override;   // 풀로 들어갈 때
	
	void Launch(const FProjectileParams& Params);
	virtual void Stop();

protected:
	virtual void Tick(float DeltaTime) override;
	
private:
	bool bIsMoving = true;

	float MoveSpeed = 200.f;
	
	float ElapsedTime = 0.0f;
	float TargetDuration = 1.0f;
	
	FVector ForwardVector;

	virtual void Move(float DeltaTime);
	virtual void Arrive();
	
};