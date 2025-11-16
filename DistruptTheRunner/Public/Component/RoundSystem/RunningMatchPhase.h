// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MatchPhaseBase.h"
#include "RunningMatchPhase.generated.h"

class ADTRCharacter;
class ADTRPlayerController;
class ADTRMainGameMode;

UCLASS(Blueprintable)
class DISTRUPTTHERUNNER_API URunningMatchPhase : public UMatchPhaseBase
{
	GENERATED_BODY()

public:
	
	virtual void Server_OnMatchPhaseEnter() override;
	virtual void Server_OnMatchPhaseExit() override;
private:
	//PROPERTY
	UPROPERTY()
	TWeakObjectPtr<ADTRMainGameMode> CachedGameMode;

	UPROPERTY()
	TWeakObjectPtr<ADTRPlayerController> RunningPlayer;
	
	//METHOD
	void Server_SelectRunningPlayer();
	void Server_ResetPlayers();
	void Server_PreparePlayers();
};
