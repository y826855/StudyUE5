#include "FlockManager.h"
#include "GameManager.h"

AFlockManager::AFlockManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AFlockManager::BeginPlay()
{
	Super::BeginPlay();
}

void AFlockManager::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	if (auto Manager = UGameManager::Get(GetWorld()))
	{
		Manager->FlockManager = this;
	}
}

void AFlockManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 1. 관리 목록 정리
	FlockArray.RemoveAll([](const TScriptInterface<IFlockAgentInterface>& Agent) {
		return Agent.GetObject() == nullptr;
	});
	
	if (!FlockSpec || FlockArray.Num() == 0) return;
	
	UpdateFlockPhysics(DeltaTime);
	
	DrawFlockDebug();
}

void AFlockManager::SpawnFlock(TSubclassOf<ATestRobot> RobotClass, int32 Amount, float Radius)
{
}

void AFlockManager::RegisterRobot(AActor* NewActor)
{
	if (NewActor && NewActor->Implements<UFlockAgentInterface>())
	{
		TScriptInterface<IFlockAgentInterface> NewAgent;
		NewAgent.SetObject(NewActor);
		NewAgent.SetInterface(Cast<IFlockAgentInterface>(NewActor));
        
		FlockArray.Add(NewAgent);
	}
}

void AFlockManager::UpdateFlockPhysics(float DeltaTime)
{
	for (const TScriptInterface<IFlockAgentInterface>& Agent : FlockArray)
	{
		// 1. 유효성 검사 (TScriptInterface는 내부 오브젝트 유효성을 체크함)
		if (!Agent.GetInterface()) continue;

		// 2. 인터페이스 함수 호출
		float NRadius = Agent->GetNeighborRadius();
		float SDist = Agent->GetSeparationDistance();

		// 3. 힘 계산 및 전달
		FVector SteeringForce = CalculateSteeringForce(Agent, NRadius, SDist);
        
		// 로봇 내부에서 실제 이동을 처리하도록 명령만 내림
		Agent->UpdateFlockVelocity(SteeringForce, DeltaTime, FlockSpec->MaxSpeed);
	}
}

FVector AFlockManager::CalculateSteeringForce(const TScriptInterface<IFlockAgentInterface>& TargetAgent, float NeighborRadius, float SeparationDistance)
{
    // 1. 초기화 및 유효성 검사
    FVector Separation(0.f);
    FVector Alignment(0.f);
    FVector Cohesion(0.f);
    int32 NeighborCount = 0;

    if (!TargetAgent.GetInterface() || !FlockSpec)
    {
        return FVector::ZeroVector;
    }

    // 인터페이스가 구현된 실제 액터 포인터 획득
    AActor* TargetActor = Cast<AActor>(TargetAgent.GetObject());
    if (!TargetActor) return FVector::ZeroVector;

    FVector MyLoc = TargetActor->GetActorLocation();

    // 2. 이웃 탐색 루프
    for (const TScriptInterface<IFlockAgentInterface>& Neighbor : FlockArray)
    {
        // 자기 자신 제외 및 유효성 검사
        if (TargetAgent == Neighbor || !Neighbor.GetInterface()) continue;

        AActor* NeighborActor = Cast<AActor>(Neighbor.GetObject());
        if (!NeighborActor) continue;

        FVector NeighborLoc = NeighborActor->GetActorLocation();
        float Distance = FVector::Dist(MyLoc, NeighborLoc);

        // 인지 범위(NeighborRadius) 내에 있는 경우만 계산
        if (Distance > 0 && Distance < NeighborRadius)
        {
            // [Separation] 너무 가까우면 반대 방향으로 밀어내는 힘
            if (Distance < SeparationDistance)
            {
                FVector Diff = MyLoc - NeighborLoc;
                Diff.Normalize();
                // 거리에 반비례하여 가까울수록 더 강하게 밀어냄
                Separation += (Diff / Distance);
            }

            // [Alignment] 이웃들의 현재 속도 합산
            Alignment += NeighborActor->GetVelocity();

            // [Cohesion] 이웃들의 위치 합산
            Cohesion += NeighborLoc;

            NeighborCount++;
        }
    }

    // 3. 최종 Steering Force 산출
    FVector SteerForce(0.f);

    if (NeighborCount > 0)
    {
        // 평균값 계산
        Separation /= (float)NeighborCount;
        Alignment /= (float)NeighborCount;
        Cohesion /= (float)NeighborCount;

        // Alignment: 이웃의 평균 방향으로 정렬 (Desired Velocity - Current Velocity 형태가 정석이나 여기선 방향성만 계산)
        Alignment = Alignment.GetSafeNormal() * FlockSpec->MaxSpeed;

        // Cohesion: 평균 위치로 향하는 벡터 계산
        Cohesion = (Cohesion - MyLoc).GetSafeNormal() * FlockSpec->MaxSpeed;

        // 데이터 에셋의 가중치(Weight) 적용
        SteerForce += Separation * FlockSpec->SeparationWeight;
        SteerForce += Alignment * FlockSpec->AlignmentWeight;
        SteerForce += Cohesion * FlockSpec->CohesionWeight;
    }

    // 4. 결과값 제한 및 평면 고정
    SteerForce.Z = 0.f; // XY축만 사용
    
    // MaxForce로 힘의 크기를 제한하여 갑작스러운 튕김 방지
    return SteerForce.GetClampedToMaxSize(FlockSpec->MaxForce);
}

void AFlockManager::DrawFlockDebug()
{
	UWorld* World = GetWorld();
	if (!World) return;

	for (const TScriptInterface<IFlockAgentInterface>& Agent : FlockArray)
	{
		if (!Agent.GetInterface()) continue;

		AActor* Actor = Cast<AActor>(Agent.GetObject());
		if (!Actor) continue;

		float NRadius = Agent->GetNeighborRadius();
		float SDist = Agent->GetSeparationDistance();
        
		FVector Loc = Actor->GetActorLocation();
		FVector Vel = Actor->GetVelocity();

		// 1. 인지 범위 (초록색 원 - 두께 3.0)
		DrawDebugCircle(World, Loc, NRadius, 32, FColor::Green, false, -1.f, 0, 3.0f, FVector(1, 0, 0), FVector(0, 1, 0));
        
		// 2. 분리 범위 (빨간색 원 - 두께 3.0)
		DrawDebugCircle(World, Loc, SDist, 32, FColor::Red, false, -1.f, 0, 3.0f, FVector(1, 0, 0), FVector(0, 1, 0));

		// 3. 방향 화살표 (하늘색 - 두께 5.0으로 강조)
		if (Vel.Size() > 10.f)
		{
			FVector ArrowEnd = Loc + (Vel.GetSafeNormal() * 100.f); 
			// 마지막 인자가 Thickness입니다. 5.0f 정도로 주면 아주 잘 보입니다.
			DrawDebugDirectionalArrow(World, Loc, ArrowEnd, 40.f, FColor::Cyan, false, -1.f, 0, 5.0f);
		}

		// 4. 로봇 정면 방향 (노란색 선 - 두께 3.0)
		DrawDebugLine(World, Loc, Loc + (Actor->GetActorForwardVector() * 60.f), FColor::Yellow, false, -1.f, 0, 3.0f);
	}
}