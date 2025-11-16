// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DTRWidgetCharacterEntryHolder.generated.h"

class ADTRGameState;
class UButton;
class ADTRCharacter;
class UWrapBox;
class UDTRWidgetCharacterEntry;
class UDataAsset_CharacterList;

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API UDTRWidgetCharacterEntryHolder : public UUserWidget
{
	GENERATED_BODY()

protected:
	
	virtual void NativeConstruct() override;
private:
	//PROPERTY
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> CharacterEntryHolder;

	UPROPERTY(meta= (BindWidget))
	TObjectPtr<UButton> ReadyButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UDTRWidgetCharacterEntry> CharacterEntryWidgetClass;

	UPROPERTY()
	TWeakObjectPtr<ADTRCharacter> UICharacter;

	UPROPERTY()
	TWeakObjectPtr<ADTRGameState> CachedGameState;

	uint8 SelectedCharacterDataIndex = 0;

	//METHOD
	UFUNCTION()
	void OnCharacterSelected(uint8 CharacterDataIndex);

	UFUNCTION()
	void OnReadyButtonClicked();
};
