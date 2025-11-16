// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_CharacterList.generated.h"

struct FDTRCharacterData;

UCLASS()
class DISTRUPTTHERUNNER_API UDataAsset_CharacterList : public UDataAsset
{
	GENERATED_BODY()

public:

	UPROPERTY(EditDefaultsOnly)
	TArray<FDTRCharacterData> CharacterList;
};
