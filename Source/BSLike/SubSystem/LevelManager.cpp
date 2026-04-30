#include "LevelManager.h"

#include "BSLike/Camera/TopDownCamera.h"
#include "BSLike/Flock/FlockManager.h"
#include "BSLike/Player/MoveCharacter.h"


ULevelManager* ULevelManager::Get(const UObject* WorldContextObject)
{
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		return World->GetSubsystem<ULevelManager>();
	}
	return nullptr;
}

void ULevelManager::Deinitialize()
{
	// 월드 파괴 시 참조를 명시적으로 해제하여 GC를 돕습니다.[cite: 5]
	PlayerCharacter = nullptr;
	TopDownCamera = nullptr;
	FlockManager = nullptr;

	Super::Deinitialize();
}

// --- 등록 API 구현 ---

void ULevelManager::RegisterPlayer(AMoveCharacter* InPlayer)
{
	if (IsValid(InPlayer))
	{
		PlayerCharacter = InPlayer;
		UE_LOG(LogTemp, Log, TEXT("LevelManager: Player Registered Successfully."));
	}
}

void ULevelManager::RegisterCamera(ATopDownCamera* InCamera)
{
	if (IsValid(InCamera))
	{
		TopDownCamera = InCamera;
		UE_LOG(LogTemp, Log, TEXT("LevelManager: Camera Registered Successfully."));
	}
}

void ULevelManager::RegisterFlockManager(AFlockManager* InManager)
{
	if (IsValid(InManager))
	{
		FlockManager = InManager;
		UE_LOG(LogTemp, Log, TEXT("LevelManager: FlockManager Registered Successfully."));
	}
}

