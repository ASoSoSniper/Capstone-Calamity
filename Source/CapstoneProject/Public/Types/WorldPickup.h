// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WorldPickup.generated.h"

USTRUCT(BlueprintType)
struct FWorldPickup
{
	GENERATED_USTRUCT_BODY()

private:
	UPROPERTY(EditAnywhere) FString pickupName;

public:
	FWorldPickup() : pickupName(TEXT("")) {}
	FWorldPickup(const FString& inTitle) : pickupName(inTitle) {}
	const FString GetPickupTitle() const;
};
