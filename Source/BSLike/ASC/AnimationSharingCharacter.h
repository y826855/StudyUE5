#pragma once

#include "GameFramework/Character.h"
#include "AnimationSharingCharacter.generated.h"

UCLASS(Abstract)
class BSLIKE_API AAnimationSharingCharacter : public ACharacter
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Animation")
	virtual int32 GetCurrentState() const;

	UFUNCTION()
	virtual void UpdateAnimSharingState(int32 OutState);
	
protected:	
	virtual void BeginPlay() override;

};
