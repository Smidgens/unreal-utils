// smidgens @ github 

#pragma once

#include "CoreMinimal.h"
#include "Engine/CancellableAsyncAction.h"
#include "SMTimedLerpAction.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSMTimedLerpAction_OnStep, float, Alpha);

/**
 * 
 */
UCLASS(meta=(ExposedAsyncProxy="Action"))
class SMUTILS_API USMTimedLerpAction : public UCancellableAsyncAction
{
	GENERATED_BODY()

public:

	// exit callback
	UPROPERTY(BlueprintAssignable)
	FSMTimedLerpAction_OnStep Completed {};

	// called every tick while action is active with alpha 0-1
	UPROPERTY(BlueprintAssignable, meta=(DisplayAfter="Completed"))
	FSMTimedLerpAction_OnStep Tick {};

	// spawns a new action
	UFUNCTION(BlueprintCallable, DisplayName="Timed Lerp", meta = (Duration=2.0, BlueprintInternalUseOnly = "true", WorldContext = "WorldContextObject"), Category = "Flow Control")
	static USMTimedLerpAction* DoLerp(const UObject* WorldContextObject, const float Duration);

	virtual void Activate() override;
	virtual void Cancel() override;
	virtual bool IsActive() const override;
	virtual UWorld* GetWorld() const override;

private:

	UPROPERTY()
	const UObject* WorldContext { nullptr };

	// high speed timer
	UPROPERTY()
	FTimerHandle TickTimer {};

	UPROPERTY()
	double Elapsed { 0.0 };

	UPROPERTY()
	double LerpDuration { 2.0 };

	float TimerInterval { 0.00001 };
	
};
