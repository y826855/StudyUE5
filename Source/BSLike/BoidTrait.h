// BoidTrait.h
#pragma once
#include "BoidFragment.h"
#include "MassEntityTraitBase.h"
#include "BoidTrait.generated.h"

UCLASS(meta = (DisplayName = "Boid"))
class UBoidTrait : public UMassEntityTraitBase
{
	GENERATED_BODY()
public:
	virtual void BuildTemplate(FMassEntityTemplateBuildContext& BuildContext, 
							   const UWorld& World) const override;

	UPROPERTY(EditAnywhere, Category = "Boid")
	FBoidParameterFragment Parameters;
};