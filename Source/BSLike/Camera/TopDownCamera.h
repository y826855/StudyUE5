#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TopDownCamera.generated.h"


UCLASS()
class BSLIKE_API ATopDownCamera : public AActor
{
	GENERATED_BODY()
    
public:    
	ATopDownCamera();

protected:
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;

public:    
	virtual void Tick(float DeltaTime) override;

	// 블루프린트에서 컴포넌트 리스트에 보이게 설정
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* Camera;


protected:

	UPROPERTY()
	AActor* Target;
	AActor* GetTarget();

	void MoveToTarget();
	
};
