// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "MatchPhaseBase.generated.h"

DECLARE_DELEGATE(FOnEndMatchPhaseDelegate);

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API UMatchPhaseBase : public UObject
{
	GENERATED_BODY()

public:
	//PROPERTY
	FOnEndMatchPhaseDelegate OnEndMatchPhaseDelegate;
	
	//METHOD
	virtual void Server_OnMatchPhaseEnter();
	virtual void Server_OnMatchPhaseExit();
protected:
	//PROPERTY
	UPROPERTY()
	bool bInProgress = false;
	
	//METHOD
	void Server_EndMatchPhase();
};
