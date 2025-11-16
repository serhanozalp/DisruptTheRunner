// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/GameMode/DTRCharacterSelectionGameMode.h"
#include "Framework/DTRGameState.h"
#include "Framework/DTRPlayerState.h"

ADTRCharacterSelectionGameMode::ADTRCharacterSelectionGameMode()
{
	PrimaryActorTick.bCanEverTick = false;
	
	bUseSeamlessTravel = true;
}

void ADTRCharacterSelectionGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (!CachedGameState.IsValid())
	{
		CachedGameState = GetGameState<ADTRGameState>();
	}
}

void ADTRCharacterSelectionGameMode::Server_CheckTransitionToMainLevel()
{
	if (!CachedGameState.IsValid())
	{
		return;
	}
	
	for (APlayerState* PlayerState : CachedGameState->PlayerArray)
	{
		ADTRPlayerState* DTRPlayerState = CastChecked<ADTRPlayerState>(PlayerState);
		if (!DTRPlayerState->GetIsReadyForTransition())
		{
			return;
		}
	}
	FString Options = FString::Printf(TEXT("?listen?ExpectedPlayerCount=%d"), CachedGameState->PlayerArray.Num());
	GetWorld()->ServerTravel(TEXT("/Game/DistruptTheRunner/Level/L_Main") + Options);
}

