#pragma once

#include "AnimationSharingCharacter.h"
#include "AnimationStates.h"
#include "TestRobot.generated.h"


UCLASS()
class BSLIKE_API ATestRobot : public AAnimationSharingCharacter
{
	GENERATED_BODY()
public:
	
	virtual void UpdateAnimSharingState(int32 OutState) override;
	virtual int32 GetCurrentState() const override;

protected:
	ETestSharingState CurrentState = ETestSharingState::Idle;
};
