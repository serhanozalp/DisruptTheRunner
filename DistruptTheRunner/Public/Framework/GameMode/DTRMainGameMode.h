// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DTRMainGameMode.generated.h"

class ADTRPawn;
class ADTRPlayerController;
class ADTRGameState;
class ADTRCharacter;

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API ADTRMainGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	ADTRMainGameMode();
	
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	virtual void HandleSeamlessTravelPlayer(AController*& Controller) override;
	virtual void Logout(AController* Exiting) override;

	const TArray<ADTRPlayerController*>& GetPlayerList() const { return PlayerList; }
	TSubclassOf<ADTRCharacter> GetRunningCharacterClass() const { return RunningCharacterClass; }
	TSubclassOf<ADTRPawn> GetDisruptorPawnClass() const { return DisrupterPawnClass; }
private:
	//PROPERTY
	uint8 ExpectedPlayerCount = 0;
	uint8 TraveledPlayerCount = 0;

	UPROPERTY()
	TArray<ADTRPlayerController*> PlayerList;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<ADTRCharacter> RunningCharacterClass;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<ADTRPawn> DisrupterPawnClass;

	//METHOD
	void Server_OnAllPlayersTraveled();
};
