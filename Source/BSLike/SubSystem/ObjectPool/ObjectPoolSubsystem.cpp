#include "ObjectPoolSubsystem.h"
#include "ObjectPooledActorInterface.h"
#include "ObjectPoolSettings.h"
#include "Kismet/GameplayStatics.h"

DECLARE_LOG_CATEGORY_CLASS(LogObjectPool, Display, All);

UObjectPool::UObjectPool()
{
}

bool UObjectPool::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	switch (WorldType)
	{
	case EWorldType::None:
		return false;
	case EWorldType::Game:
		return true;
	case EWorldType::Editor:
		return false;
	case EWorldType::PIE:
		return true;
	case EWorldType::EditorPreview:
		return false;
	case EWorldType::GamePreview:
		return true;
	case EWorldType::GameRPC:
		return true;
	case EWorldType::Inactive:
		return false;
	}

	return Super::DoesSupportWorldType(WorldType);
}

void UObjectPool::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	const UObjectPoolSettings* Settings = GetDefault<UObjectPoolSettings>();

	for (TTuple<TSubclassOf<AActor>, FPooledActorSettings> Element : Settings->InitialActorsToPool)
	{
		if (!AddActorType(Element.Key, Element.Value))
		{
			UE_LOG(LogObjectPool, Error, TEXT("Failed to spawn initial count of actor class \"%s\""),
			       IsValid(Element.Key) ? *Element.Key->GetDisplayNameText().ToString() : *FString("Unknown class"))
		}
	}
}

void UObjectPool::Deinitialize()
{
	const UObjectPoolSettings* Settings = GetDefault<UObjectPoolSettings>();

	// 설정 확인
	if (!Settings || !Settings->bDestroyOnEndPlay)
	{
		Super::Deinitialize();
		return;
	}

	// 1. 참조(&)를 사용하여 불필요한 복사 방지
	for (auto& PoolPair : Pool)
	{
		auto& ActiveArray = PoolPair.Value.Get<0>();
		auto& InactiveArray = PoolPair.Value.Get<1>();

		// 활성 액터 정리
		for (AActor* Actor : ActiveArray)
		{
			if (IsValid(Actor))
			{
				Actor->Destroy();
			}
		}
		ActiveArray.Empty();

		// 비활성 액터 정리
		for (AActor* Actor : InactiveArray)
		{
			if (IsValid(Actor))
			{
				Actor->Destroy();
			}
		}
		InactiveArray.Empty();
	}

	Pool.Empty();

	Super::Deinitialize();
}

bool UObjectPool::Push(AActor* Actor)
{
	if (IsValid(Actor))
	{
		if (Actor->GetClass()->ImplementsInterface(UObjectPooledActor::StaticClass()))
		{
			if (!Pool.Contains(Actor->GetClass()))
			{
				if (!AddActorType(Actor->GetClass(), FPooledActorSettings(0, true)))
				{
					UE_LOG(LogObjectPool, Error, TEXT("Pushed actor of type \"%s\" did not already exist in pool and could not be added either"),
					       *Actor->GetClass()->GetDisplayNameText().ToString())
					return false;
				}

				if (!Pool.Contains(Actor->GetClass()))
				{
					return false;
				}
			}

			TTuple<TArray<AActor*>, TArray<AActor*>>* Subpools = Pool.Find(Actor->GetClass());
			Subpools->Key.Remove(Actor);
			Subpools->Value.AddUnique(Actor);
			IObjectPooledActor::Execute_OnPushedToPool(Actor);
			return true;
		}
	}

	return false;
}

bool UObjectPool::Pull(const TSubclassOf<AActor> Class, AActor*& Actor_Out)
{
	TTuple<TArray<AActor*>, TArray<AActor*>>* Subpool = Pool.Find(Class);
	if (!Subpool)
	{
		if (!AddActorType(Class, FPooledActorSettings(0, true)))
		{
			UE_LOG(LogObjectPool, Error, TEXT("Pulled actor type \"%s\" did not already exist in pool and could not be added either"), *Class->GetDisplayNameText().ToString())
			return false;
		}

		Subpool = Pool.Find(Class);
		if (!Subpool)
		{
			UE_LOG(LogObjectPool, Error, TEXT("Could not find subpool even after adding actor type"))
			return false;
		}
	}

	AActor* PulledActor = nullptr;

	// inactive pool
	for (AActor* Element : Subpool->Value)
	{
		if (IsValid(Element))
		{
			PulledActor = Element;
			Actor_Out = PulledActor;
			Subpool->Value.Remove(PulledActor);
			break;
		}
	}

	if (IsValid(PulledActor))
	{
		Subpool->Key.AddUnique(PulledActor);
		IObjectPooledActor::Execute_OnPulledFromPool(PulledActor);
		Actor_Out = PulledActor;
		return true;
	} else
	{
		FPooledActorSettings* Settings = ActivePoolSettings.Find(Class);
		if (Settings && Settings->bCanExpand)
		{
			PulledActor = SpawnNewActor(Class);
			if (!IsValid(PulledActor))
			{
				return false;
			}
			Subpool->Key.AddUnique(PulledActor);
			IObjectPooledActor::Execute_OnPulledFromPool(PulledActor);
			Actor_Out = PulledActor;
			return true;
		}

		return false;
	}
}

AActor* UObjectPool::SpawnNewActor(const TSubclassOf<AActor>& Class) const
{
	if (UWorld* World = this->GetWorld(); World != nullptr)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		AActor* NewActor = World->SpawnActor<AActor>(Class.Get(), FVector(0, 0, 0), FRotator(0, 0, 0), Params);
		if (!IsValid(NewActor))
		{
			UE_LOG(LogObjectPool, Error, TEXT("Failed to spawn actor of class \"%s\""), *Class->GetDisplayNameText().ToString())
			return nullptr;
		}

		return NewActor;
	}
	return nullptr;
}

bool UObjectPool::AddActorType(TSubclassOf<AActor> Class, FPooledActorSettings ActorSettings)
{
	if (IsValid(Class))
	{
		if (!UKismetSystemLibrary::DoesClassImplementInterface(Class, UObjectPooledActor::StaticClass()))
		{
			UE_LOG(LogObjectPool, Error, TEXT("The actor class \"%s\" does not implement the \"%s\" interface"), *Class->GetDisplayNameText().ToString(),
			       *UObjectPooledActor::StaticClass()->GetDisplayNameText().ToString())
			return false;
		}

		if (!Pool.Contains(Class))
		{
			TArray<AActor*> InactivePool;

			ActivePoolSettings.Add(Class, ActorSettings);

			for (int i = 0; i < ActorSettings.InitialSpawnCount; ++i)
			{
				AActor* NewActor = SpawnNewActor(Class);
				if (!IsValid(NewActor))
				{
					UE_LOG(LogObjectPool, Error, TEXT("AddActorType() failed to spawn new actor"))
					continue;
				}
				InactivePool.AddUnique(NewActor);
				IObjectPooledActor::Execute_OnPushedToPool(NewActor);
			}

			Pool.Add(Class, TTuple<TArray<AActor*>, TArray<AActor*>>(TArray<AActor*>(), InactivePool));
			return true;
		}
	}

	return false;
}

void UObjectPool::ReservePool(TSubclassOf<AActor> Class, int32 Amount)
{
	if (!Class || Amount <= 0) return;

	// 1. 해당 클래스에 대한 풀 데이터 구조가 없다면 생성 (AddActorType 활용 가능)
	if (!Pool.Contains(Class))
	{
		// 기본 세팅으로 추가하거나, 이미 ActivePoolSettings에 있다면 그것을 활용
		FPooledActorSettings* Settings = ActivePoolSettings.Find(Class);
		AddActorType(Class, Settings ? *Settings : FPooledActorSettings());
	}

	auto& TargetPool = Pool[Class];
	TArray<AActor*>& InactiveArray = TargetPool.Get<1>();

	// 2. 메모리 예약 (포인터 배열의 공간 확보)
	InactiveArray.Reserve(InactiveArray.Num() + Amount);

	// 3. 실제 액터를 생성하여 비활성화 풀에 미리 채워둠 (Warm-up)
	for (int32 i = 0; i < Amount; ++i)
	{
		AActor* NewActor = SpawnNewActor(Class);
		if (NewActor)
		{
			// 이 오픈소스의 Push 로직을 활용해 비활성화 상태로 풀에 넣음
			Push(NewActor);
		}
	}
    
	UE_LOG(LogTemp, Log, TEXT("[ObjectPool] Initialized %d actors for %s"), Amount, *Class->GetName());
}

void UObjectPool::ClearPool(TSubclassOf<AActor> Class)
{
	if (!Pool.Contains(Class)) return;

	auto& TargetPool = Pool[Class];
	TArray<AActor*>& ActiveArray = TargetPool.Get<0>();
	TArray<AActor*>& InactiveArray = TargetPool.Get<1>();

	// 활성/비활성 상태의 모든 액터를 순회하며 파괴
	auto DestroyLambda = [](TArray<AActor*>& ActorArray) {
		for (AActor* Actor : ActorArray)
		{
			if (IsValid(Actor))
			{
				Actor->Destroy();
			}
		}
		ActorArray.Empty();
	};

	DestroyLambda(ActiveArray);
	DestroyLambda(InactiveArray);

	Pool.Remove(Class);
}
