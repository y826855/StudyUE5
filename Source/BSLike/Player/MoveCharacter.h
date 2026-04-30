#pragma once
#include "GameFramework/Character.h"
#include "CoreMinimal.h"
#include "EnhancedInputSubsystemInterface.h"
#include "InputAction.h"
#include "BSLike/Weapon/WeaponBase.h"
#include "MoveCharacter.generated.h"

UCLASS()
class BSLIKE_API AMoveCharacter : public ACharacter
{
	GENERATED_BODY()
	
protected:
	
 	virtual void BeginPlay() override;
 	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void PostInitializeComponents() override;
 	virtual void Tick(float DeltaTime) override;
    
 	void MoveInput(const FInputActionValue& Value);
	void AimInput(const FInputActionValue& Value);
	void FireInput(const FInputActionValue& Value);
	
 	void DoMove(float Right, float Forward);
	void UpdateLookAt();

// --- 인풋 액션 ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* InputMappingContext;

 	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
 	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* AimAction;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* FireAction;

// --- 무기 ---
	//TODO 장비 컴포넌트 제작해서 무기 장착 해제 구현필요함
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	AWeaponBase* Weapon;
	
private:
	
	UPROPERTY()
	AActor* CameraActor;
	
	void DisplayDebugInfo();
	AActor* GetCameraActor();
};
