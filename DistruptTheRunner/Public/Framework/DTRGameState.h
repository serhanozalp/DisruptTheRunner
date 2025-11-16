// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "DTRGameState.generated.h"

class URoundSystemComponent;
class UDataAsset_CharacterList;

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API ADTRGameState : public AGameStateBase
{
	GENERATED_BODY()

public:

	ADTRGameState();
	
	UDataAsset_CharacterList* GetCharacterListDataAsset() const { return CharacterListDataAsset; }
	URoundSystemComponent* GetRoundSystemComponent() const { return RoundSystemComponent; }
protected:

	virtual void BeginPlay() override;
private:

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<URoundSystemComponent> RoundSystemComponent;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UDataAsset_CharacterList> CharacterListDataAsset;
};
