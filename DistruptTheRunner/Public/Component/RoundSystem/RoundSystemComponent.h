// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RoundSystemComponent.generated.h"


class UMatchPhaseBase;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DISTRUPTTHERUNNER_API URoundSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:

	URoundSystemComponent();

	void Server_Initialize();
private:
	//PROPERTY
	UPROPERTY()
	TArray<UMatchPhaseBase*> MatchPhaseList;

	UPROPERTY()
	TObjectPtr<UMatchPhaseBase> CurrentMatchPhase;

	//METHOD
	void Server_NextPhase();
	void Server_ChangeMatchPhase(UMatchPhaseBase* NewMatchPhase);
};
