#pragma once

#include "CoreMinimal.h"
#include "GunBase.h"
#include "Pistol.generated.h"

UCLASS()
class BSLIKE_API APistol : public AGunBase
{
	GENERATED_BODY()
public:

	virtual void Fire() override;
	virtual void Reload() override;

	//총알 쏘는 연출
};
