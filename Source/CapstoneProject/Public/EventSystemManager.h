// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameFramework/Actor.h"
#include "Objective.h"
#include "EventSystemManager.generated.h"

USTRUCT(BlueprintType)
struct FEventOption
{
	GENERATED_USTRUCT_BODY();

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString title = "Quest for B (Rewards)";
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (MultiLine = "true")) FString description = "By choosing B, you will have to complete these tasks: 1; 2; 3;";
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<UObjective*> objectives;
};

USTRUCT(BlueprintType)
struct FWorldEvent : public FTableRowBase
{
	GENERATED_USTRUCT_BODY();

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString title = "Choose a letter";
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (MultiLine = "true")) FString description = "Do you choose A or B?";
	UPROPERTY(EditAnywhere, BlueprintReadWrite) UTexture2D* image;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) TArray<FEventOption> options;
};

USTRUCT(BlueprintType)
struct FScheduledEvent
{
	GENERATED_USTRUCT_BODY();

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FString eventName;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int daysAhead = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int ticksAhead = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEventTriggered, const FWorldEvent&, event, ABaseHex*, instigatorHex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEventClosed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnObjectiveTriggered, UObjective*, objective);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnObjectiveClosed);

struct FDateTickUpdate;

UCLASS(HideCategories = (Rendering, Replication, Input, Actor, LOD, HLOD, Collision, Physics, Cooking, Events, WorldPartition, Events, DataLayers, Tags, ComponentReplication, Activation, Variable, AssetUserData))
class CAPSTONEPROJECT_API AEventSystemManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AEventSystemManager();

	UFUNCTION(BlueprintCallable, BlueprintPure) static AEventSystemManager* GetEventSystemManager();
	UFUNCTION(BlueprintCallable) static void TriggerEvent(FName eventKey, ABaseHex* instigatorHex = nullptr);
	static FWorldEvent* GetEvent(FName eventKey);
	UFUNCTION(BlueprintCallable) static void ScheduleEvent(FName eventKey, int daysAhead, int ticksAhead);

	UFUNCTION(BlueprintCallable) void CloseActiveEvent();
	UFUNCTION(BlueprintCallable) void CloseActiveObjective();
	UFUNCTION(BlueprintCallable) void SelectOption(const FEventOption& option);

	UPROPERTY(BlueprintAssignable) FOnEventTriggered onEventTriggered;
	UPROPERTY(BlueprintAssignable) FOnEventClosed onEventClosed;
	UPROPERTY(BlueprintAssignable) FOnObjectiveTriggered onObjectiveTriggered;
	UPROPERTY(BlueprintAssignable) FOnObjectiveClosed onObjectiveClosed;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION() void CompleteObjective(UObjective* objective);
	UFUNCTION() void HandleDateTick(const FDateTickUpdate& date);

	static AEventSystemManager* eventManager;

	UFaction* playerFaction = nullptr;
	FWorldEvent* activeEvent = nullptr;
	ABaseHex* activeEventInstigator = nullptr;
	TMap<long long int, FName> scheduledEvents;
	TQueue<TPair<FName, ABaseHex*>> queuedEvents;

	UObjective* activeObjective;
	TSet<UObjective*> dockedObjectives;
	TQueue<UObjective*> queuedObjectives;
	
	UPROPERTY(EditAnywhere, Category = "Event Systems") UDataTable* eventTable;
	UPROPERTY(EditAnywhere, Category = "Event Systems") TArray<FScheduledEvent> scriptedEvents;
	static const FString eventSearchContext;
};
