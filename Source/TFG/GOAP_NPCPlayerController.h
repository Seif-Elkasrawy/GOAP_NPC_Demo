/**
	GOAP NPC: Goal-Oriented Action Planning for Non-Player Characters
	Copyright © 2026 Seifeldin Elkasrawy
	Part of a fork of GOAP NPC by Narratech Laboratories, released under the MIT License (see LICENSE).
 */
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GOAP_NPCPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class TFG_API AGOAP_NPCPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	virtual void SetupInputComponent() override;

	void KillNearestAgent();
	void JamNearestDoor();
	void CycleDebugDraw();
	void ReloadLevel();

	UFUNCTION(Exec)
	void DestroyPawnByName(FString ActorName, bool bDestroyControllerToo = false);

	/** Debug exec: jams or unjams the first door whose name contains DoorName. */
	UFUNCTION(Exec)
	void SetDoorJammed(FString DoorName, bool bJammed);
};
