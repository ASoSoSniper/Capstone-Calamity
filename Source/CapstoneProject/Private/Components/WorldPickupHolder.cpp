// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/WorldPickupHolder.h"

const TSet<TSharedPtr<FWorldPickup>>& IWorldPickupHolder::GetPickups() const
{
	return heldPickups;
}

void IWorldPickupHolder::TakePickups(const TArray<TSharedPtr<FWorldPickup>>& pickups)
{
	heldPickups.Append(pickups);
}

void IWorldPickupHolder::DropPickups(const TArray<TSharedPtr<FWorldPickup>>& pickups)
{
	for (const TSharedPtr<FWorldPickup> pickup : pickups)
	{
		if (heldPickups.Contains(pickup)) 
			heldPickups.Remove(pickup);
	}
}

void IWorldPickupHolder::HandoffPickups(IWorldPickupHolder* reciever)
{
	TArray<TSharedPtr<FWorldPickup>> handoffs;
	for (TSharedPtr<FWorldPickup>& pickup : heldPickups)
	{
		handoffs.Add(pickup);
	}

	reciever->TakePickups(handoffs);
	heldPickups.Empty();
}

void IWorldPickupHolder::HandoffPickups(const TArray<TSharedPtr<FWorldPickup>>& pickups, IWorldPickupHolder* reciever)
{
	TArray<TSharedPtr<FWorldPickup>> handoffs;
	for (const TSharedPtr<FWorldPickup>& pickup : pickups)
	{
		if (heldPickups.Contains(pickup))
		{
			handoffs.Add(pickup);
			heldPickups.Remove(pickup);
		}
	}

	reciever->TakePickups(handoffs);
}

FString IWorldPickupHolder::DisplayPickups() const
{
	FString displayText;

	int count = 0;

	for (const TSharedPtr<FWorldPickup>& p : heldPickups)
	{
		displayText += p->GetPickupTitle();
		if (++count < heldPickups.Num())
		{
			displayText += ", ";
		}
	}

	return displayText;
}
