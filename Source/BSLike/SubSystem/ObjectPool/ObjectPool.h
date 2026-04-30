#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

//LINK : https://github.com/bennystarfighter/UnrealEngine-ObjectPool

class FObjectPoolModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};