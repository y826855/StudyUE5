#include "TopDownCamera.h"
#include "LevelManager.h"
#include "BSLike/Player/MoveCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

ATopDownCamera::ATopDownCamera()
{
	PrimaryActorTick.bCanEverTick = true;

	// 1. 루트 컴포넌트 생성 (SceneComponent)
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));

	// 2. SpringArm 생성 및 루트에 부착
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
    
	// 기본값 세팅 (블루프린트에서 수정 가능)
	SpringArm->TargetArmLength = 800.f;
	SpringArm->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	SpringArm->bDoCollisionTest = false; // 쿼터뷰에서 벽 투과 방지용

	// 3. Camera 생성 및 SpringArm 끝(Socket)에 부착
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
}

void ATopDownCamera::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		PC->SetViewTarget(this);
	}
}

void ATopDownCamera::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (auto LM = ULevelManager::Get(this))
	{
		LM->TopDownCamera = this;
		UE_LOG(LogTemp, Warning, TEXT("ATopDownCamera::PostInitializeComponents"));
	}
	else
		UE_LOG(LogTemp, Warning, TEXT("LV MANAGER IS NONE"));

}

void ATopDownCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MoveToTarget();
	
}

AActor* ATopDownCamera::GetTarget()
{
	if (Target) return Target;

	if (auto LM = ULevelManager::Get(this))
	{
		Target = LM->PlayerCharacter;
		return Target;
	}
	
	return nullptr;
}

void ATopDownCamera::MoveToTarget()
{
	AActor* CurrentTarget = GetTarget();
	if (!CurrentTarget) return;

	// 1. 현재 위치와 목표 위치 가져오기
	FVector CurrentLocation = GetActorLocation();
	FVector TargetLocation = CurrentTarget->GetActorLocation();

	// 2. 부드러운 이동 계산 (VInterpTo)
	float InterpSpeed = 5.0f; 
	FVector NewLocation = FMath::VInterpTo(
		CurrentLocation, 
		TargetLocation, 
		GetWorld()->GetDeltaSeconds(), 
		InterpSpeed
	);

	// 3. 실제 위치 업데이트
	SetActorLocation(NewLocation);
}
