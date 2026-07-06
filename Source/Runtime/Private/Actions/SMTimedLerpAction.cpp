// smidgens @ github

#include "Actions/SMTimedLerpAction.h"

USMTimedLerpAction* USMTimedLerpAction::DoLerp(const UObject* WorldContextObject, const float Duration)
{
	USMTimedLerpAction* Action = NewObject<USMTimedLerpAction>();
	Action->WorldContext = WorldContextObject;
	// Register with the game instance to avoid being garbage collected
	Action->LerpDuration = Duration;
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

void USMTimedLerpAction::Activate()
{
	const UWorld* World = GetWorld();

	if(!IsValid(World))
	{
		Cancel();
		return;
	}

	World->GetTimerManager().SetTimer(TickTimer,
	FTimerDelegate::CreateLambda([WeakThis = TWeakObjectPtr(this)]()
	{
		// passing weak just in case 
		if(!WeakThis.IsValid())
		{
			return;
		}

		const float Alpha = FMath::Clamp(WeakThis->Elapsed / WeakThis->LerpDuration, 0.0, 1.0);

		WeakThis->Tick.Broadcast(Alpha);

		WeakThis->Elapsed += WeakThis->TimerInterval;

		if (WeakThis->Elapsed >= WeakThis->LerpDuration)
		{
			WeakThis->Tick.Broadcast(1.0);
			WeakThis->Completed.Broadcast(1.0);
			WeakThis->Cancel();
		}

	}),
	TimerInterval, true);

}

void USMTimedLerpAction::Cancel()
{
	Super::Cancel();
	
	if (TickTimer.IsValid() && IsValid(WorldContext))
	{
		WorldContext->GetWorld()->GetTimerManager().ClearTimer(TickTimer);
	}
}

bool USMTimedLerpAction::IsActive() const
{
	return TickTimer.IsValid() && Super::IsActive();
}

UWorld* USMTimedLerpAction::GetWorld() const
{
	if (!IsValid(WorldContext))
	{
		return nullptr;
	}
	return WorldContext->GetWorld();
}
