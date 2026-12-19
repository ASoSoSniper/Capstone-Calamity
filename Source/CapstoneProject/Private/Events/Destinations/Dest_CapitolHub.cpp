// Fill out your copyright notice in the Description page of Project Settings.


#include "Events/Destinations/Dest_CapitolHub.h"

ABaseHex* UDest_CapitolHub::GetEventDestination(UFaction* faction, ABaseHex* instigator) const
{
	const TSet<ABuilding*> capitols = faction->GetBuildingsOfType(SpawnableBuildings::Capitol);

	for (const auto cap : capitols)
	{
		return cap->GetHex();
	}

	return nullptr;
}
