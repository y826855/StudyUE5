#pragma once

#include "CoreMinimal.h"
#include "FlockSpecDataAsset.h"
#include "BSLike/ASC/TestRobot.h"
#include "FlockManager.generated.h"


UCLASS()
class BSLIKE_API AFlockManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AFlockManager();

protected:
	virtual void BeginPlay() override;

public:
	virtual void PostInitializeComponents() override;
	virtual void Tick(float DeltaTime) override;

	// 1. 직접 스폰하는 함수
	UFUNCTION(BlueprintCallable, Category = "Flock")
	void SpawnFlock(TSubclassOf<ATestRobot> RobotClass, int32 Amount, float Radius);

	// 2. 이미 존재하는 로봇을 등록하는 함수
	UFUNCTION(BlueprintCallable, Category = "Flock")
	void RegisterRobot(AActor* NewActor);

protected:
	// TWeakObjectPtr를 사용하여 로봇이 파괴되어도 매니저가 안전하게 감지할 수 있도록 함
	UPROPERTY()
	TArray<TScriptInterface<IFlockAgentInterface>> FlockArray;

	// Flock 로직용 변수들 (에디터에서 조절 가능)
	UPROPERTY(EditAnywhere, Category = "Flock Settings")
	float AlignmentWeight = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Flock|Constraints")
	UFlockSpecDataAsset* FlockSpec = nullptr; 
private:
	
	void UpdateFlockPhysics(float DeltaTime);

	FVector CalculateSteeringForce(const TScriptInterface<IFlockAgentInterface>& Agent, float NeighborRadius, float SeparationDistance);
	void DrawFlockDebug();
};