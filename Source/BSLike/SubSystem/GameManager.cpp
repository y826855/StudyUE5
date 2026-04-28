#include "GameManager.h"

UGameManager* UGameManager::Get(const UObject* WorldContextObject)
{
	if (UGameInstance* GI = Cast<UGameInstance>(WorldContextObject->GetWorld()->GetGameInstance()))
		return GI->GetSubsystem<UGameManager>();
	return nullptr;
}
