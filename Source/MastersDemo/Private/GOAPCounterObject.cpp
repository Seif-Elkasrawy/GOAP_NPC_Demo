// Fill out your copyright notice in the Description page of Project Settings.


#include "GOAPCounterObject.h"

// Sets default values
AGOAPCounterObject::AGOAPCounterObject()
{
	PrimaryActorTick.bCanEverTick = false;

}

void AGOAPCounterObject::Register(AActor* who)
{
	if (who == nullptr)
		return;

	registeredActors.AddUnique(who);
}

int32 AGOAPCounterObject::GetRegisteredCount() const
{
	return registeredActors.Num();
}

bool AGOAPCounterObject::IsConditionMet_Implementation() const
{
	// requiredCount > 0 guards a misauthored 0, which would otherwise announce at game start.
	return requiredCount > 0 && registeredActors.Num() >= requiredCount;
}

FAtom AGOAPCounterObject::GetBroadcastAtom_Implementation() const
{
	FAtom atom;
	atom.name = countAtomName;
	atom.value = true;
	return atom;
}

