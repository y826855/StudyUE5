#pragma once
#include "MassProcessor.h"
#include "BoidSteeringProcessor.generated.h"

UCLASS()
class UBoidSteeringProcessor : public UMassProcessor
{
	GENERATED_BODY()
public:
	UBoidSteeringProcessor();

protected:
	virtual void ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager) override;
	virtual void Execute(FMassEntityManager& EntityManager, FMassExecutionContext& Context) override;

private:
	FMassEntityQuery EntityQuery;
};