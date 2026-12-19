// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Reward.generated.h"

class UFaction;
class ABaseHex;

UCLASS()
class CAPSTONEPROJECT_API UReward : public UDataAsset
{
	GENERATED_BODY()

public:
	virtual void ApplyReward(UFaction* faction, ABaseHex* instigatorHex = nullptr);
	UFUNCTION(BlueprintCallable, BlueprintPure) virtual FString GetRewardText() const;
	UFUNCTION(BlueprintCallable, BlueprintPure) bool HiddenReward() const;
protected:
	UPROPERTY(EditAnywhere, Category = "Display") bool hiddenInWorldEvent = false;
};
