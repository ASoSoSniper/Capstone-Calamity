// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Events/Destinations/EventDestination.h"
#include "Dest_CapitolHub.generated.h"

/**
 * 
 */
UCLASS()
class CAPSTONEPROJECT_API UDest_CapitolHub : public UEventDestination
{
	GENERATED_BODY()
	
public:
	virtual ABaseHex* GetEventDestination(UFaction* faction, ABaseHex* instigator = nullptr) const override final;
};
