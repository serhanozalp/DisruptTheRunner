// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/RoundSystem/RoundSystemComponent.h"

#include "Component/RoundSystem/RunningMatchPhase.h"
#include "Component/RoundSystem/ShoppingMatchPhase.h"

URoundSystemComponent::URoundSystemComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void URoundSystemComponent::Server_Initialize()
{
	MatchPhaseList.Add(NewObject<URunningMatchPhase>(GetOwner()));
	MatchPhaseList.Add(NewObject<UShoppingMatchPhase>(GetOwner()));
	
	for (UMatchPhaseBase* MatchPhase : MatchPhaseList)
	{
		MatchPhase->OnEndMatchPhaseDelegate.BindLambda([this]()
		{
			if (IsValid(this))
			{
				Server_NextPhase();
			}
		});
	}

	Server_NextPhase();
}

void URoundSystemComponent::Server_NextPhase()
{
	uint8 NextMatchPhaseIndex = 0;
	if (CurrentMatchPhase)
	{
		uint8 CurrentMatchPhaseIndex = MatchPhaseList.IndexOfByKey(CurrentMatchPhase);
		if (CurrentMatchPhaseIndex != INDEX_NONE)
		{
			NextMatchPhaseIndex = ++CurrentMatchPhaseIndex % MatchPhaseList.Num();
		}
	}
	Server_ChangeMatchPhase(MatchPhaseList[NextMatchPhaseIndex]);
}

void URoundSystemComponent::Server_ChangeMatchPhase(UMatchPhaseBase* NewMatchPhase)
{
	if (CurrentMatchPhase)
	{
		CurrentMatchPhase->Server_OnMatchPhaseExit();
	}
	CurrentMatchPhase = NewMatchPhase;
	CurrentMatchPhase->Server_OnMatchPhaseEnter();
}
