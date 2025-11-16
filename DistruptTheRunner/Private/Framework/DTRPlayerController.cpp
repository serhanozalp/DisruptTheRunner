// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/DTRPlayerController.h"

#include "Pawn/Character/DTRCharacter.h"
#include "DataAsset/DataAsset_CharacterList.h"
#include "DataType/FDTRCharacterData.h"
#include "Framework/DTRGameState.h"
#include "Framework/DTRPlayerState.h"
#include "Framework/GameMode/DTRMainGameMode.h"
#include "Pawn/DTRPawn.h"

void ADTRPlayerController::ServerRPC_SetPlayerReadyForTransition_Implementation(uint8 InCharacterDataIndex)
{
	GetPlayerState<ADTRPlayerState>()->Server_SetReadyForTransition(InCharacterDataIndex);
}

void ADTRPlayerController::Server_PrepareForRunningPhase(bool IsRunner)
{
	ADTRMainGameMode* GameMode = GetWorld()->GetAuthGameMode<ADTRMainGameMode>();

	FDTRCharacterData* CharacterData = GetCharacterData();
	if (!CharacterData->IsValid())
	{
		return;
	}

	if (IsRunner)
	{
		bDidPlayerRunThisRound = true;

		ADTRCharacter* RunningCharacter = GetWorld()->SpawnActor<ADTRCharacter>(GameMode->GetRunningCharacterClass(), FTransform::Identity);
		RunningCharacter->Server_Initialize(*CharacterData);
		Possess(RunningCharacter);
	}
	else
	{
		ADTRPawn* DisrupterPawn = GetWorld()->SpawnActor<ADTRPawn>(GameMode->GetDisruptorPawnClass(), FTransform::Identity);
		Possess(DisrupterPawn);
	}
}

FDTRCharacterData* ADTRPlayerController::GetCharacterData() const
{
	ADTRGameState* GameState = GetWorld()->GetGameStateChecked<ADTRGameState>();
	return &GameState->GetCharacterListDataAsset()->CharacterList[GetPlayerState<ADTRPlayerState>()->GetCharacterDataIndex()];
}


