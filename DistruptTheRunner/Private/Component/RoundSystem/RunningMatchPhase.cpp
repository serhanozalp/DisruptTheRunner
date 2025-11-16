// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/RoundSystem/RunningMatchPhase.h"

#include "Framework/DTRPlayerController.h"
#include "Framework/GameMode/DTRMainGameMode.h"

void URunningMatchPhase::Server_OnMatchPhaseEnter()
{
	Super::Server_OnMatchPhaseEnter();
	
	CachedGameMode = CastChecked<ADTRMainGameMode>(GetWorld()->GetAuthGameMode());

	Server_ResetPlayers();
	Server_SelectRunningPlayer();
}

void URunningMatchPhase::Server_OnMatchPhaseExit()
{
	Super::Server_OnMatchPhaseExit();
}

void URunningMatchPhase::Server_SelectRunningPlayer()
{
	if (!CachedGameMode.IsValid())
	{
		return;
	}

	for (ADTRPlayerController* Player : CachedGameMode->GetPlayerList())
	{
		if (!Player->bDidPlayerRunThisRound)
		{
			RunningPlayer = Player;
			Server_PreparePlayers();
			return;
		}
	}

	Server_EndMatchPhase();
}

void URunningMatchPhase::Server_ResetPlayers()
{
	if (!CachedGameMode.IsValid())
	{
		return;
	}
	
	for (ADTRPlayerController* Player : CachedGameMode->GetPlayerList())
	{
		Player->bDidPlayerRunThisRound = false;
	}
}

void URunningMatchPhase::Server_PreparePlayers()
{
	if (!RunningPlayer.IsValid())
	{
		return;
	}

	for (ADTRPlayerController* Player : CachedGameMode->GetPlayerList())
	{
		if (Player == RunningPlayer)
		{
			Player->Server_PrepareForRunningPhase(true);
		}
		else
		{
			Player->Server_PrepareForRunningPhase(false);
		}
	}
}
