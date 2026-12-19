// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Objective.h"
#include "Events/Destinations/EventDestination.h"
#include "Types/WorldPickup.h"
#include "Obj_CarryToDest.generated.h"

UCLASS()
class CAPSTONEPROJECT_API UObj_CarryToDest : public UObjective
{
	GENERATED_BODY()
	
public:
	virtual void SetupObjective(UFaction* faction, ABaseHex* instigatorHex = nullptr) override;

protected:
	virtual void CleanupObjective() override;

private:
	UFUNCTION() void HandleTroopAdded(ABaseHex* hex);

	UPROPERTY(EditAnywhere) FString worldPickupName;
	UPROPERTY(EditAnywhere) UEventDestination* eventSource;
	UPROPERTY(EditAnywhere) UEventDestination* eventTarget;

	ABaseHex* destinationHex;
	TSharedPtr<FWorldPickup> spawnedPickup;
};
