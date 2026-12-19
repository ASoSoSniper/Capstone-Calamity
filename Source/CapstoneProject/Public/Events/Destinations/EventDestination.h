// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Faction.h"
#include "EventDestination.generated.h"

/**
 * 
 */
UCLASS()
class CAPSTONEPROJECT_API UEventDestination : public UDataAsset
{
	GENERATED_BODY()
	
public:
	virtual ABaseHex* GetEventDestination(UFaction* faction, ABaseHex* instigator = nullptr) const;
};
