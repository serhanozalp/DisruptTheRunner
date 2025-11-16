// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MatchPhaseBase.h"
#include "ShoppingMatchPhase.generated.h"

UCLASS(Blueprintable)
class DISTRUPTTHERUNNER_API UShoppingMatchPhase : public UMatchPhaseBase
{
	GENERATED_BODY()

public:
	
	virtual void Server_OnMatchPhaseEnter() override;
	virtual void Server_OnMatchPhaseExit() override;
};
