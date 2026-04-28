#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "FlockAgentInterface.generated.h"

UINTERFACE(MinimalAPI)
class UFlockAgentInterface : public UInterface { GENERATED_BODY() };

class BSLIKE_API IFlockAgentInterface
{
	GENERATED_BODY()

public:
	virtual float GetNeighborRadius() const = 0;
	
	virtual float GetSeparationDistance() const = 0;
	
	virtual void UpdateFlockVelocity(FVector SteeringForce, float DeltaTime, float MaxSpeed) = 0;
};