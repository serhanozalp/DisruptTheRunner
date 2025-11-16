// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DTRCharacterSelectionGameMode.generated.h"


class ADTRGameState;

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API ADTRCharacterSelectionGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	
	ADTRCharacterSelectionGameMode();
	void Server_CheckTransitionToMainLevel();
protected:

	virtual void BeginPlay() override;
private:

	TWeakObjectPtr<ADTRGameState> CachedGameState;
};
