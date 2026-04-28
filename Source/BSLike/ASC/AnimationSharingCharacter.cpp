#include "AnimationSharingCharacter.h"
#include "AnimationSharingManager.h"

int32 AAnimationSharingCharacter::GetCurrentState() const
{
	return 0;
}

void AAnimationSharingCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (UAnimationSharingManager* AnimSharingMgr = UAnimationSharingManager::GetAnimationSharingManager(GetWorld()))
	{
		FUpdateActorHandle UpdateHandle;
		// BindUFunction 대신 BindUObject 사용
		UpdateHandle.BindUObject(this, &AAnimationSharingCharacter::UpdateAnimSharingState);
		AnimSharingMgr->RegisterActor(this, UpdateHandle);
	}
}

void AAnimationSharingCharacter::UpdateAnimSharingState(int32 OutState)
{
}
