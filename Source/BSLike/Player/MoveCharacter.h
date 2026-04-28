#pragma once
#include "GameFramework/Character.h"
#include "CoreMinimal.h"
#include "EnhancedInputSubsystemInterface.h"
#include "InputAction.h"
#include "MoveCharacter.generated.h"

UCLASS()
class BSLIKE_API AMoveCharacter : public ACharacter
{
	GENERATED_BODY()
protected:
    
 	void MoveInput(const FInputActionValue& Value);
 	void DoMove(float Right, float Forward);

 protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* InputMappingContext;
	
 	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
 	UInputAction* MoveAction;

 protected:
 	void DisplayDebugInfo();
	
 	virtual void BeginPlay() override;
 	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PostInitializeComponents() override;
};
