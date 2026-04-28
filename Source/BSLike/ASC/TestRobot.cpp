#include "TestRobot.h"

void ATestRobot::UpdateAnimSharingState(int32 OutState)
{
	Super::UpdateAnimSharingState(OutState);

	OutState = 0;
	UE_LOG(LogTemp, Log, TEXT("%s Registered to Animation Sharing Manager"), *GetName());
}

int32 ATestRobot::GetCurrentState() const
{
	return static_cast<uint8>(CurrentState);
}
