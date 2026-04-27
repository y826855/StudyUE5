// BoidTrait.cpp
#include "BoidTrait.h"
#include "MassEntityTemplateRegistry.h"
#include "MassCommonFragments.h"
#include "BoidFragment.h"

void UBoidTrait::BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, const UWorld& World) const
{
    BuildContext.AddFragment<FTransformFragment>();
    BuildContext.AddFragment<FBoidVelocityFragment>();
    BuildContext.AddFragment<FBoidSteeringFragment>();  // 추가
    BuildContext.AddFragment_GetRef<FBoidParameterFragment>() = Parameters;
}