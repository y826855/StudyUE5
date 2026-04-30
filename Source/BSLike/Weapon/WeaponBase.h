#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.generated.h"

UCLASS(Abstract)
class BSLIKE_API AWeaponBase : public AActor
{
	GENERATED_BODY()
public:

	virtual void OnRequestAttack(){}
};
