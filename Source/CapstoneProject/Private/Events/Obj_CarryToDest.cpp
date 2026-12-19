// Fill out your copyright notice in the Description page of Project Settings.


#include "Events/Obj_CarryToDest.h"
#include "Troop.h"

void UObj_CarryToDest::SetupObjective(UFaction* faction, ABaseHex* instigatorHex)
{
	if (!eventTarget)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("WARNING: No destination func set"));
		return;
	}

	ABaseHex* sourceHex = nullptr;
	if (eventSource)
		sourceHex = eventSource->GetEventDestination(faction);
	else if (instigatorHex)
		sourceHex = instigatorHex;

	if (!sourceHex)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("WARNING: No source hex set"));
		return;
	}

	Super::SetupObjective(faction, sourceHex);

	spawnedPickup = MakeShared<FWorldPickup>(worldPickupName);
		
	sourceHex->TakePickups({ spawnedPickup });
	destinationHex = eventTarget->GetEventDestination(faction, sourceHex);

	destinationHex->onTroopsAdded.AddDynamic(this, &UObj_CarryToDest::HandleTroopAdded);
}

void UObj_CarryToDest::CleanupObjective()
{
	Super::CleanupObjective();

	destinationHex->onTroopsAdded.RemoveDynamic(this, &UObj_CarryToDest::HandleTroopAdded);
	destinationHex = nullptr;
	spawnedPickup = nullptr;
}

void UObj_CarryToDest::HandleTroopAdded(ABaseHex* hex)
{
	for (const auto& troop : hex->troopsInHex)
	{
		ATroop* troopCast = Cast<ATroop>(troop);
		if (troopCast->GetPickups().Contains(spawnedPickup))
		{
			troopCast->DropPickups({ spawnedPickup });
			CompleteObjective();
			return;
		}
	}
}
