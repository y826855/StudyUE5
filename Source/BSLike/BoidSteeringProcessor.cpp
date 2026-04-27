#include "BoidSteeringProcessor.h"
#include "MassCommonFragments.h"
#include "MassEntityManager.h"
#include "BoidFragment.h"
#include "BoidMovementProcessor.h"
#include "MassExecutionContext.h"

UBoidSteeringProcessor::UBoidSteeringProcessor()
{
    ExecutionFlags = (int32)EProcessorExecutionFlags::All;
    // MovementProcessor보다 먼저 실행되어야 함
    ProcessingPhase = EMassProcessingPhase::PrePhysics;
    //ExecutionOrder.ExecuteBefore.Add(UBoidMovementProcessor::StaticClass()->GetFName());
    // 변경 후 — 문자열로 직접 지정
    //ExecutionOrder.ExecuteBefore.Add(TEXT("BoidMovementProcessor"));
}

void UBoidSteeringProcessor::ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager)
{
    EntityQuery.AddRequirement<FTransformFragment>(EMassFragmentAccess::ReadOnly);
    EntityQuery.AddRequirement<FBoidVelocityFragment>(EMassFragmentAccess::ReadOnly);
    EntityQuery.AddRequirement<FBoidParameterFragment>(EMassFragmentAccess::ReadOnly);
    EntityQuery.AddRequirement<FBoidSteeringFragment>(EMassFragmentAccess::ReadWrite);
    EntityQuery.RegisterWithProcessor(*this);
}

void UBoidSteeringProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
    // 전체 Entity 데이터를 먼저 수집 (이 부분은 동일)
    TArray<FVector> AllPositions;
    TArray<FVector> AllVelocities;

    // 1. 데이터 수집 루프 수정
    // 인자에서 EntityManager를 제거하고 Context만 전달합니다.
    EntityQuery.ForEachEntityChunk(Context, [&](FMassExecutionContext& IterContext)
    {
        // IterContext를 사용하여 뷰를 가져옵니다.
        const TConstArrayView<FTransformFragment> Transforms = IterContext.GetFragmentView<FTransformFragment>();
        const TConstArrayView<FBoidVelocityFragment> Velocities = IterContext.GetFragmentView<FBoidVelocityFragment>();

        for (int32 i = 0; i < IterContext.GetNumEntities(); i++)
        {
            AllPositions.Add(Transforms[i].GetTransform().GetLocation());
            AllVelocities.Add(Velocities[i].Velocity);
        }
    });

    // 2. 3규칙 계산 루프 수정
    EntityQuery.ForEachEntityChunk(Context, [&](FMassExecutionContext& IterContext)
    {
        const TConstArrayView<FTransformFragment> Transforms = IterContext.GetFragmentView<FTransformFragment>();
        const TConstArrayView<FBoidParameterFragment> Params = IterContext.GetFragmentView<FBoidParameterFragment>();
        // 쓰기 권한이 있는 데이터는 Mutable로 가져옵니다.
        const TArrayView<FBoidSteeringFragment> Steerings = IterContext.GetMutableFragmentView<FBoidSteeringFragment>();

        for (int32 i = 0; i < IterContext.GetNumEntities(); i++)
        {
            const FVector MyPos = Transforms[i].GetTransform().GetLocation();
            const float Radius  = Params[i].PerceptionRadius;

            FVector SeparationSum = FVector::ZeroVector;
            FVector AlignmentSum  = FVector::ZeroVector;
            FVector CohesionSum   = FVector::ZeroVector;
            int32 NeighborCount   = 0;

            for (int32 j = 0; j < AllPositions.Num(); j++)
            {
                if (i == j) continue;

                const FVector ToOther = AllPositions[j] - MyPos;
                const float DistSq = ToOther.SizeSquared(); // 성능을 위해 제곱 사용 권장

                if (DistSq < Radius * Radius && DistSq > 0.f)
                {
                    const float Dist = FMath::Sqrt(DistSq);
                    SeparationSum -= ToOther.GetSafeNormal() / Dist;
                    AlignmentSum += AllVelocities[j];
                    CohesionSum += AllPositions[j];
                    NeighborCount++;
                }
            }

            if (NeighborCount > 0)
            {
                AlignmentSum /= NeighborCount;
                CohesionSum = (CohesionSum / NeighborCount) - MyPos;
            }

            Steerings[i].Separation = SeparationSum;
            Steerings[i].Alignment  = AlignmentSum;
            Steerings[i].Cohesion   = CohesionSum;
        }
    });
}