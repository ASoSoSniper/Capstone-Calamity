// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Types/WorldPickup.h"
#include "WorldPickupHolder.generated.h"

UINTERFACE(MinimalAPI)
class UWorldPickupHolder : public UInterface
{
	GENERATED_BODY()
};

class CAPSTONEPROJECT_API IWorldPickupHolder
{
	GENERATED_BODY()

public:
	const TSet<TSharedPtr<FWorldPickup>>& GetPickups() const;
	virtual void TakePickups(const TArray<TSharedPtr<FWorldPickup>>& pickups);
	virtual void DropPickups(const TArray<TSharedPtr<FWorldPickup>>& pickups);
	void HandoffPickups(IWorldPickupHolder* reciever);
	void HandoffPickups(const TArray<TSharedPtr<FWorldPickup>>& pickups, IWorldPickupHolder* reciever);
	FString DisplayPickups() const;

private:
	TSet<TSharedPtr<FWorldPickup>> heldPickups;
};
