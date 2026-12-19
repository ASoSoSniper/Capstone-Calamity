// Fill out your copyright notice in the Description page of Project Settings.


#include "Types/PointOfInterest.h"
#include "CapstoneProjectGameModeBase.h"

FString FPointOfInterest::GetPointTitle() const
{
	return pointTitle;
}
const TArray<UReward*>& FPointOfInterest::GetRewards() const
{
	return rewards;
}
void FPointOfInterest::ApplyRewards(UFaction* faction, ABaseHex* instigatorHex)
{
	for (UReward* reward : rewards)
	{
		reward->ApplyReward(faction, instigatorHex);
	}
}
FString FPointOfInterest::GetWorldDisplay() const
{
	FString message = pointTitle + FString::Printf(TEXT(" - <img id=\":time:\"/> %d day%s\n"), daysRemaining,
		daysRemaining > 1 ? TEXT("s") : TEXT(""));

	for (const UReward* reward : rewards)
	{
		if (!reward->HiddenReward())
			message += reward->GetRewardText();
	}

	return message;
}
int32 FPointOfInterest::GetDaysToComplete() const
{
	return daysRemaining;
}
bool FPointOfInterest::Work()
{
	if (WorkCompleted()) return false;

	if (!ACapstoneProjectGameModeBase::GetDateUpdates()->minuteTick) return false;

	minutes++;
	if (minutes < 2) return false;

	hoursRemaining++;
	minutes = 0;
	if (hoursRemaining < 24) return false;

	daysRemaining--;
	hoursRemaining = 0;

	return WorkCompleted();
}
bool FPointOfInterest::WorkCompleted() const
{
	return daysRemaining <= 0;
}
float FPointOfInterest::GetWorkProgress() const
{
	long int daysToMinutes = (daysToComplete - daysRemaining) * 1440;
	long int hoursToMinutes = hoursRemaining * 60;

	long int totalMinutes = daysToComplete * 1440;
	long int currentMinutes = minutes + hoursToMinutes + daysToMinutes;

	return static_cast<float>(currentMinutes) / static_cast<float>(totalMinutes);
}