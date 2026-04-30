#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameManager.generated.h"

UCLASS()
class UGameManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	static UGameManager* Get(const UObject* WorldContextObject);
};
