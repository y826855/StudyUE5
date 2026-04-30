#pragma once

#include "CoreMinimal.h"
#include "BSLike/Weapon/WeaponBase.h"
#include "NiagaraSystem.h"
#include "Projectile/Bullet.h"
#include "GunBase.generated.h"

UCLASS(Abstract)
class BSLIKE_API AGunBase: public AWeaponBase
{
	GENERATED_BODY()
public:
	AGunBase();
	virtual void BeginPlay() override;

protected:
// --- 총기 컴포넌트 ---
	// 1. 컴포넌트 구조 정의
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> RootScene;
	
	// 실제 총기 메쉬 (스태틱 혹은 스켈레탈)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> GunMesh;

// --- 풀링할 총알 설정 ---
	// 에디터에서 발사할 총알 블루프린트 클래스를 선택합니다.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Projectile")
	TSubclassOf<ABullet> BulletClass;
	
// --- 총기 기본 스탯 ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Ammo")
	int32 MaxAmmo = 30;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Ammo")
	int32 CurrentAmmo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Ammo")
	int32 ReservePoolObjectCount = 100;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Ammo")
	int32 RequireAmmo = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Time")
	float ReloadTime = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Time")
	float FireRate = 0.1f; // 연사 속도 (초 단위)

// --- 정확도 및 반동 ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Accuracy")
	float SpreadAngle = 2.0f; // 탄퍼짐 각도

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Accuracy")
	float SpreadRecoveryRate = 5.0f; // 탄퍼짐 회복 속도

// --- 이동 관련 ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GunStats|Movement")
	float MovementSpeedModifier = 1.0f; // 총기 장착 시 이속 배율 (예: 0.8이면 20% 느려짐)

// --- 비주얼 및 오디오 이펙트 (나이아가라 권장) ---
	// 총구 위치용 소켓 이름 (메쉬에서 설정한 이름과 맞춰야 함)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	FName MuzzleSocketName = TEXT("FireLocation");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TObjectPtr<UNiagaraSystem> MuzzleFlashFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TObjectPtr<UNiagaraSystem> ImpactFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effects")
	TObjectPtr<USoundBase> FireSound;
	

	virtual void OnRequestAttack() override final { Fire(); }
	
// --- 주요 함수 ---
	virtual ABullet* SpawnBulletFromPool();
	virtual FProjectileParams MakeBulletDataParams() const;
	virtual void Fire();
	virtual void Reload(){}
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	void FireDelay();
	void ResetFire();
	bool bCanFire = true;
	FTimerHandle FireTimerHandle;
};