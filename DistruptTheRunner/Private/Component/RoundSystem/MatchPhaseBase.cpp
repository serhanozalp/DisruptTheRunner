// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/RoundSystem/MatchPhaseBase.h"

void UMatchPhaseBase::Server_OnMatchPhaseEnter()
{
	bInProgress = true;
}

void UMatchPhaseBase::Server_OnMatchPhaseExit()
{
	bInProgress = false;
}

void UMatchPhaseBase::Server_EndMatchPhase()
{
	OnEndMatchPhaseDelegate.ExecuteIfBound();
}
