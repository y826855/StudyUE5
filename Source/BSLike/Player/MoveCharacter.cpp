#include "MoveCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "LevelManager.h"
#include "BSLike/Camera/TopDownCamera.h"


void AMoveCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}

void AMoveCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMoveCharacter::MoveInput);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Triggered, this, &AMoveCharacter::AimInput);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &AMoveCharacter::FireInput);
	}
}

void AMoveCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (ULevelManager* LM = ULevelManager::Get(this))
	{
		LM->RegisterPlayer(this);
	}
}

void AMoveCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
    
	UpdateLookAt();
}

void AMoveCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);
}

void AMoveCharacter::AimInput(const FInputActionValue& Value)
{
	//TODO 마우스가 아닐 경우 처리
}

void AMoveCharacter::FireInput(const FInputActionValue& Value)
{
	if (!Weapon) return;
	
	Weapon->OnRequestAttack();
}


void AMoveCharacter::DoMove(float Right, float Forward)
{
	auto Camera = GetCameraActor(); 
	if (GetController() || Camera)
	{
		//TODO 카메라가 회전 했을때만 벡터를 재계산 할까?
		AddMovementInput(Camera->GetActorRightVector(), Right);
		AddMovementInput(Camera->GetActorForwardVector(), Forward);
	}
}

void AMoveCharacter::UpdateLookAt()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;

	FHitResult HitResult;
	// Visibility 채널을 통해 마우스 아래의 지점을 찾음
	if (PC->GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
	{
		FVector MouseLocation = HitResult.ImpactPoint;
		FVector CharacterLocation = GetActorLocation();

		// 높이(Z) 값을 캐릭터와 동일하게 맞춰서 캐릭터가 바닥으로 고꾸라지지 않게 함
		FVector TargetDirection = FVector(MouseLocation.X, MouseLocation.Y, CharacterLocation.Z) - CharacterLocation;

		if (!TargetDirection.IsNearlyZero())
		{
			// 방향 벡터를 회전값으로 변환
			FRotator LookAtRotation = TargetDirection.Rotation();
            
			// 즉시 회전시키려면 SetActorRotation, 부드럽게 하려면 RInterpTo 사용
			SetActorRotation(FRotator(0.f, LookAtRotation.Yaw, 0.f));
		}
	}
}

void AMoveCharacter::DisplayDebugInfo()
{
	
}

AActor* AMoveCharacter::GetCameraActor()
{
	if (CameraActor) return CameraActor;

	if (auto LM = ULevelManager::Get(this))
	{
		if (!LM->TopDownCamera) return nullptr;
		
		CameraActor = LM->TopDownCamera;
		return CameraActor;
	}
	
	return nullptr;
}

