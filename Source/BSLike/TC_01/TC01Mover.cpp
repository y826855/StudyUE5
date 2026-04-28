// Fill out your copyright notice in the Description page of Project Settings.

#include "TC01Mover.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

// Sets default values
ATC01Mover::ATC01Mover()
{
	PrimaryActorTick.bCanEverTick = true;
	UE_LOG(LogTemp, Warning, TEXT("Hello"));
}

void ATC01Mover::BeginPlay()
{
	Super::BeginPlay();
}

void ATC01Mover::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Started, this, &ATC01Mover::MoveInput);
	}
}

void ATC01Mover::MoveInput(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Warning, TEXT("INPUT!"));
	
	CurrentInput = Value.Get<FVector2D>(); 
	DoMove(CurrentInput.X, CurrentInput.Y);
}

void ATC01Mover::DoMove(float Right, float Forward)
{
	auto random =FMath::FRandRange(0.f, 100.f); 
	bCanMove = random >= MoveProbability;
	if (!bCanMove) return;
	
	LastLocation = GetActorLocation();

	auto MoveBonus = random / 100.f;
	
	FVector MovedLocation = GetActorLocation();
	MovedLocation += GetActorRightVector() * Right * MoveInterval * MoveBonus;
	MovedLocation += GetActorForwardVector() * Forward * MoveInterval * MoveBonus;

	SetActorLocation(MovedLocation, true);
}

void ATC01Mover::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	DisplayDebugInfo();

}

void ATC01Mover::DisplayDebugInfo()
{
	if (!GEngine) return;

	// 위치 정보
	FVector CurrentLoc = GetActorLocation();
	GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Cyan, 
		FString::Printf(TEXT("Location : %s"), *CurrentLoc.ToString()));

	// 이동 성공
	FString CanMoveResult = bCanMove ? "true" : "false";
	GEngine->AddOnScreenDebugMessage(1, 0.1f, FColor::Magenta, 
		FString::Printf(TEXT("MoveSuccess?  %s"), *CanMoveResult));
	
	// 이동 정보
	auto MovedVector = FVector::Dist(LastLocation, GetActorLocation());
	GEngine->AddOnScreenDebugMessage(2, 0.1f, FColor::Green, 
		FString::Printf(TEXT("Move    : %0.2f"), MovedVector));

	// 입력 정보
	FString InputStatus = CurrentInput.IsNearlyZero() ? TEXT("None") : 
	FString::Printf(TEXT("X:%.2f, Y:%.2f"), CurrentInput.X, CurrentInput.Y);
	GEngine->AddOnScreenDebugMessage(3, 0.1f, FColor::Yellow, 
		FString::Printf(TEXT("Input    : %s"), *InputStatus));
}

