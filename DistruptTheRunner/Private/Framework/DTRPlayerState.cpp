// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/DTRPlayerState.h"

#include "Framework/GameMode/DTRCharacterSelectionGameMode.h"
#include "Net/UnrealNetwork.h"

ADTRPlayerState::ADTRPlayerState()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADTRPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ADTRPlayerState, CharacterDataIndex);
}

void ADTRPlayerState::Server_SetReadyForTransition(uint8 InCharacterDataIndex)
{
	CharacterDataIndex = InCharacterDataIndex;
	bIsReadyForTransition = true;

	if (ADTRCharacterSelectionGameMode* GameMode = Cast<ADTRCharacterSelectionGameMode>(GetWorld()->GetAuthGameMode()))
	{
		GameMode->Server_CheckTransitionToMainLevel();
	}
}

void ADTRPlayerState::CopyProperties(APlayerState* PlayerState)
{
	Super::CopyProperties(PlayerState);

	if (ADTRPlayerState* DTRPlayerState = Cast<ADTRPlayerState>(PlayerState))
	{
		DTRPlayerState->CharacterDataIndex = CharacterDataIndex;
	}
}
