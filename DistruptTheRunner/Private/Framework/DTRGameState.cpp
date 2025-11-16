// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/DTRGameState.h"

#include "Component/RoundSystem/RoundSystemComponent.h"

ADTRGameState::ADTRGameState()
{
	PrimaryActorTick.bCanEverTick = false;
	
	RoundSystemComponent = CreateDefaultSubobject<URoundSystemComponent>(TEXT("Round System Component"));
}

void ADTRGameState::BeginPlay()
{
	Super::BeginPlay();

	check(CharacterListDataAsset);
}
