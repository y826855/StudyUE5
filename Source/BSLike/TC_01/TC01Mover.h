// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "TC01Mover.generated.h"

class UInputAction;

UCLASS()
class BSLIKE_API ATC01Mover : public APawn
{
	GENERATED_BODY()

public:
	ATC01Mover();

protected:
	float MoveInterval = 150.f;
	float MoveProbability = 50.f;
	
	FVector2D CurrentInput = FVector2D::Zero();
	FVector LastLocation = FVector::ZeroVector;

	bool bCanMove = false;
	
protected:
	
	void MoveInput(const FInputActionValue& Value);
	void DoMove(float Right, float Forward);

protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction;
	
protected:

	virtual void Tick(float DeltaTime) override;
	void DisplayDebugInfo();
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

};
