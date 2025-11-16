// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DTRWidgetCharacterSelection.generated.h"

class UDTRWidgetCharacterEntryHolder;
class UImage;
class UBackgroundBlur;

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API UDTRWidgetCharacterSelection : public UUserWidget
{
	GENERATED_BODY()

private:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBackgroundBlur> BackgroundBlur;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	TObjectPtr<UImage> CharacterRenderTarget;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDTRWidgetCharacterEntryHolder> CharacterEntryHolder;
};
