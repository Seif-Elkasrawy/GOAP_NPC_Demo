/**
	GOAP NPC: Goal-Oriented Action Planning for Non-Player Characters
	Copyright © 2026 Seifeldin Elkasrawy
	Part of a fork of GOAP NPC by Narratech Laboratories, released under the MIT License (see LICENSE).
 */
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GOAPBroadcastable.h"
#include "GOAPCounterObject.generated.h"

/**
 * Counts how many distinct actors have registered with it and, once
 * requiredCount is reached, reports IsConditionMet() so the squad
 * coordinator announces countAtomName to every squad member. Used for the
 * heist's scene counter, terminals and vehicle: each is a Blueprint child
 * with its own requiredCount and atom name.
 */
UCLASS()
class MASTERSDEMO_API AGOAPCounterObject : public AActor, public IGOAPBroadcastable
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGOAPCounterObject();

	/** How many distinct registrations make the condition true. Must be at least 1. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Counter)
	int32 requiredCount = 1;
	
	/**
	 * Name of the atom to announce once requiredCount is reached. Kept
	 * per instance so each counter announces something distinct, e.g.
	 * "sceneCaused" or "alarmOff".
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Counter)
	FString countAtomName = TEXT("countReached");

	/** Called by an action once it has succeeded. Registering the same actor twice counts once. */
	UFUNCTION(BlueprintCallable, Category = Counter)
	void Register(AActor* who);

	/** How many distinct actors have registered so far. */
	UFUNCTION(BlueprintPure, Category = Counter)
	int32 GetRegisteredCount() const;

	// IGOAPBroadcastable
	virtual bool IsConditionMet_Implementation() const override;
	virtual FAtom GetBroadcastAtom_Implementation() const override;

private:
	/** Runtime only. Weak, so a destroyed agent leaves its entry: "who arrived" does not un-happen. */
	UPROPERTY()
	TArray<TWeakObjectPtr<AActor>> registeredActors;
};
