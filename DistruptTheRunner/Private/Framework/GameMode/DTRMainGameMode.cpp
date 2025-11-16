// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/GameMode/DTRMainGameMode.h"

#include "Pawn/Character/DTRCharacter.h"
#include "Component/RoundSystem/RoundSystemComponent.h"
#include "Framework/DTRGameState.h"
#include "GameFramework/GameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Framework/DTRPlayerController.h"
#include "Pawn/DTRPawn.h"

ADTRMainGameMode::ADTRMainGameMode()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ADTRMainGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
	Super::InitGame(MapName, Options, ErrorMessage);

	check(IsValid(RunningCharacterClass) && IsValid(DisrupterPawnClass));
	
	if (UGameplayStatics::HasOption(Options, TEXT("ExpectedPlayerCount")))
	{
		ExpectedPlayerCount = UGameplayStatics::GetIntOption(Options, TEXT("ExpectedPlayerCount"), 0);
	}
}

void ADTRMainGameMode::HandleSeamlessTravelPlayer(AController*& Controller)
{
	Super::HandleSeamlessTravelPlayer(Controller);
	
	if (ADTRPlayerController* DTRPlayerController = Cast<ADTRPlayerController>(Controller))
	{
		PlayerList.Add(DTRPlayerController);
		
		TraveledPlayerCount++;
		if (TraveledPlayerCount == ExpectedPlayerCount)
		{
			Server_OnAllPlayersTraveled();
		}
	}
}

void ADTRMainGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	if (ADTRPlayerController* DTRPlayerController = Cast<ADTRPlayerController>(Exiting))
	{
		PlayerList.Remove(DTRPlayerController);
	}
}

void ADTRMainGameMode::Server_OnAllPlayersTraveled()
{
	GetGameState<ADTRGameState>()->GetRoundSystemComponent()->Server_Initialize();
}
