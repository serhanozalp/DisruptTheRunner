// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DataType/FDTRCharacterData.h"
#include "DTRWidgetCharacterEntry.generated.h"

DECLARE_DELEGATE_OneParam(FOnCharacterSelectedDelegate, uint8);

class UButton;
class UImage;

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API UDTRWidgetCharacterEntry : public UUserWidget
{
	GENERATED_BODY()

public:
	//PROPERTY
	FOnCharacterSelectedDelegate OnCharacterSelectedDelegate;

	//METHOD
	void InitializeWithCharacterDataIndex(uint8 InCharacterDataIndex);
protected:
	
	virtual void NativeConstruct() override;
private:
	//PROPERTY
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CharacterButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> CharacterThumbnail;

	uint8 CharacterDataIndex;

	//METHOD
	UFUNCTION()
	void OnCharacterButtonClicked();
};
