// BoidMovementProcessor.cpp
#include "BoidMovementProcessor.h"
#include "BoidFragment.h"
#include "MassCommonFragments.h"
#include "MassExecutionContext.h"

UBoidMovementProcessor::UBoidMovementProcessor()
{
    // Game 단계에서 실행
    ExecutionFlags = (int32)EProcessorExecutionFlags::All;
    ProcessingPhase = EMassProcessingPhase::PrePhysics;
}

// BoidMovementProcessor.cpp
void UBoidMovementProcessor::ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager)
{
    EntityQuery.AddRequirement<FTransformFragment>(EMassFragmentAccess::ReadWrite);
    EntityQuery.AddRequirement<FBoidVelocityFragment>(EMassFragmentAccess::ReadWrite);
    EntityQuery.AddRequirement<FBoidParameterFragment>(EMassFragmentAccess::ReadOnly);
    EntityQuery.AddRequirement<FBoidSteeringFragment>(EMassFragmentAccess::ReadOnly);  // 추가
    EntityQuery.RegisterWithProcessor(*this);
}

void UBoidMovementProcessor::Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context)
{
    EntityQuery.ForEachEntityChunk(Context, [](FMassExecutionContext& Context)
    {
        const float DeltaTime = Context.GetDeltaTimeSeconds();

        TArrayView<FTransformFragment> Transforms = 
            Context.GetMutableFragmentView<FTransformFragment>();
        TArrayView<FBoidVelocityFragment> Velocities = 
            Context.GetMutableFragmentView<FBoidVelocityFragment>();
        const TConstArrayView<FBoidParameterFragment> Params = 
            Context.GetFragmentView<FBoidParameterFragment>();
        const TConstArrayView<FBoidSteeringFragment> Steerings = 
            Context.GetFragmentView<FBoidSteeringFragment>();  // 추가

        for (int32 i = 0; i < Context.GetNumEntities(); i++)
        {
            FVector& Velocity      = Velocities[i].Velocity;
            const float MaxSpeed   = Params[i].MaxSpeed;
            const FBoidSteeringFragment& Steering = Steerings[i];

            // 3규칙 가중치 적용해서 속도에 더하기
            Velocity += Steering.Separation * Params[i].SeparationWeight * DeltaTime;
            Velocity += Steering.Alignment  * Params[i].AlignmentWeight  * DeltaTime;
            Velocity += Steering.Cohesion   * Params[i].CohesionWeight   * DeltaTime;

            // 속도 제한
            if (Velocity.SizeSquared() > MaxSpeed * MaxSpeed)
                Velocity = Velocity.GetSafeNormal() * MaxSpeed;

            // 위치 업데이트
            FTransform& Transform = Transforms[i].GetMutableTransform();
            FVector NewLocation = Transform.GetLocation() + Velocity * DeltaTime;
            Transform.SetLocation(NewLocation);

            if (!Velocity.IsNearlyZero())
                Transform.SetRotation(FQuat(Velocity.Rotation()));
        }
    });
}
