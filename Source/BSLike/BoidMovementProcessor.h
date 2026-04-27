// BoidMovementProcessor.h
#pragma once
#include "MassProcessor.h"
#include "BoidMovementProcessor.generated.h"

UCLASS()
class UBoidMovementProcessor : public UMassProcessor
{
	GENERATED_BODY()
public:
	UBoidMovementProcessor();

protected:
	virtual void ConfigureQueries(const TSharedRef<FMassEntityManager>& EntityManager) override;
	virtual void Execute(FMassEntityManager& EntityManager, 
						 FMassExecutionContext& Context) override;

private:
	FMassEntityQuery EntityQuery;
};