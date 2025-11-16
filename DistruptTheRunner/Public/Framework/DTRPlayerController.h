// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DTRPlayerController.generated.h"

class ADTRPlayerState;
struct FDTRCharacterData;

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API ADTRPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	//PROPERTY
	UPROPERTY()
	bool bDidPlayerRunThisRound = false;
	
	//METHOD
	void Server_PrepareForRunningPhase(bool IsRunner);
	
	UFUNCTION(Server, Reliable)
	void ServerRPC_SetPlayerReadyForTransition(uint8 InCharacterDataIndex);

	FDTRCharacterData* GetCharacterData() const;
};
