#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "LevelManager.generated.h"

// 전방 선언으로 컴파일 속도 최적화
class AMoveCharacter;
class ATopDownCamera;
class AFlockManager;

/**
 * [설계] 뱀서라이크 스테이지의 핵심 액터 참조 및 생명 주기를 관리하는 중앙 허브
 */
UCLASS() // 이름을 battle manager로 바꿀까?
class BSLIKE_API ULevelManager : public UWorldSubsystem
{
	GENERATED_BODY()

public:
// 어디서든 간편하게 서브시스템에 접근하기 위한 정적 헬퍼 함수
	static ULevelManager* Get(const UObject* WorldContextObject);
	static float GetGlobalZOffset() { return 100.f; }

// --- 핵심 액터 참조 (Transient로 선언하여 직렬화 제외 및 성능 향상) ---
    
	UPROPERTY(Transient, BlueprintReadOnly, Category = "LevelData")
	TObjectPtr<AMoveCharacter> PlayerCharacter;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "LevelData")
	TObjectPtr<ATopDownCamera> TopDownCamera;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "LevelData")
	TObjectPtr<AFlockManager> FlockManager;

// --- 등록 API (각 액터의 BeginPlay에서 호출 권장) ---

	UFUNCTION(BlueprintCallable, Category = "LevelManager")
	void RegisterPlayer(AMoveCharacter* InPlayer);

	UFUNCTION(BlueprintCallable, Category = "LevelManager")
	void RegisterCamera(ATopDownCamera* InCamera);

	UFUNCTION(BlueprintCallable, Category = "LevelManager")
	void RegisterFlockManager(AFlockManager* InManager);

protected:
	
	/** 월드 파괴 시 안전하게 참조를 정리[cite: 5] */
	virtual void Deinitialize() override;
};