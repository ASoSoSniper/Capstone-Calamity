// Fill out your copyright notice in the Description page of Project Settings.


#include "EventSystemManager.h"
#include "UnitActions.h"
#include "CapstoneProjectGameModeBase.h"

AEventSystemManager* AEventSystemManager::eventManager = nullptr;
const FString AEventSystemManager::eventSearchContext = TEXT("Empty Context");

// Sets default values
AEventSystemManager::AEventSystemManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void AEventSystemManager::BeginPlay()
{
	Super::BeginPlay();
	
	eventManager = this;
	playerFaction = UnitActions::GetFaction(EFactions::Human);

	ACapstoneProjectGameModeBase::onDateTick.AddDynamic(this, &AEventSystemManager::HandleDateTick);

	for (const FScheduledEvent& event : scriptedEvents)
	{
		ScheduleEvent(FName(event.eventName), event.daysAhead, event.ticksAhead);
	}
}

AEventSystemManager* AEventSystemManager::GetEventSystemManager()
{
	return eventManager;
}

void AEventSystemManager::TriggerEvent(FName eventKey, ABaseHex* instigatorHex)
{
	FWorldEvent* event = GetEvent(eventKey);
	if (!event) return;

	if (eventManager->activeEvent) eventManager->queuedEvents.Enqueue({ eventKey, instigatorHex });
	else
	{
		eventManager->activeEvent = event;
		eventManager->activeEventInstigator = instigatorHex;
		eventManager->onEventTriggered.Broadcast(*eventManager->activeEvent, instigatorHex);
		ACapstoneProjectGameModeBase::SetDeltaTime(0.f);
	}
}

FWorldEvent* AEventSystemManager::GetEvent(FName eventKey)
{
	if (!eventManager || !eventManager->eventTable) return nullptr;

	FWorldEvent* event = eventManager->eventTable->FindRow<FWorldEvent>(eventKey, eventSearchContext);

	return event;
}

void AEventSystemManager::ScheduleEvent(FName eventKey, int daysAhead, int ticksAhead)
{
	long long int totalTicks = (daysAhead * 48) + ticksAhead;
	long long int currentTicks = ACapstoneProjectGameModeBase::GetDateUpdates()->totalDateTicks;
	eventManager->scheduledEvents.Add(currentTicks + totalTicks, eventKey);
}

void AEventSystemManager::CompleteObjective(UObjective* objective)
{
	if (activeObjective) queuedObjectives.Enqueue(objective);
	else
	{
		activeObjective = objective;
		onObjectiveTriggered.Broadcast(objective);
		eventManager->dockedObjectives.Remove(objective);
	}
}

void AEventSystemManager::HandleDateTick(const FDateTickUpdate& date)
{
	if (!scheduledEvents.Contains(date.totalDateTicks)) return;

	FName eventKey;
	scheduledEvents.RemoveAndCopyValue(date.totalDateTicks, eventKey);

	TriggerEvent(eventKey);
}

void AEventSystemManager::CloseActiveEvent()
{
	onEventClosed.Broadcast();
	activeEvent = nullptr;
	activeEventInstigator = nullptr;
	ACapstoneProjectGameModeBase::SetDeltaTime(ACapstoneProjectGameModeBase::prevTime);

	if (!queuedEvents.IsEmpty())
	{
		TPair<FName, ABaseHex*> event;
		queuedEvents.Dequeue(event);

		TriggerEvent(event.Key, event.Value);
	}
}

void AEventSystemManager::CloseActiveObjective()
{
	onObjectiveClosed.Broadcast();
	activeObjective = nullptr;

	if (!queuedObjectives.IsEmpty())
	{
		UObjective* objective = nullptr;
		queuedObjectives.Dequeue(objective);

		CompleteObjective(objective);
	}
}

void AEventSystemManager::SelectOption(const FEventOption& option)
{
	for (UObjective* objective : option.objectives)
	{
		dockedObjectives.Add(objective);
		objective->onObjectiveComplete.AddDynamic(this, &AEventSystemManager::CompleteObjective);
		objective->SetupObjective(playerFaction, activeEventInstigator);
	}

	CloseActiveEvent();
}
