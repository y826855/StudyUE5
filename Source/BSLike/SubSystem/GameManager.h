#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameManager.generated.h"

UCLASS()
class UGameManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	// 어디서든 접근 가능하게 전역 포인터를 보관
	UPROPERTY(BlueprintReadWrite, Category = "GameData")
	AActor* PlayerCharacter;

	UPROPERTY(BlueprintReadWrite, Category = "GameData")
	class ATopDownCamera* TopDownCamera;

	UPROPERTY(BlueprintReadWrite, Category = "GameData")
	class AFlockManager* FlockManager;
	
	
public:
	static UGameManager* Get(const UObject* WorldContextObject);
};
