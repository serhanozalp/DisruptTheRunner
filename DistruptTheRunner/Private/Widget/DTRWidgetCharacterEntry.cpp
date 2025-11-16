// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/DTRWidgetCharacterEntry.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "DataAsset/DataAsset_CharacterList.h"
#include "Framework/DTRGameState.h"
#include "Kismet/GameplayStatics.h"

void UDTRWidgetCharacterEntry::NativeConstruct()
{
	Super::NativeConstruct();

	CharacterButton->OnClicked.AddDynamic(this, &UDTRWidgetCharacterEntry::OnCharacterButtonClicked);
}

void UDTRWidgetCharacterEntry::InitializeWithCharacterDataIndex(uint8 InCharacterDataIndex)
{
	CharacterDataIndex = InCharacterDataIndex;
	
	if (ADTRGameState* GameState = Cast<ADTRGameState>(UGameplayStatics::GetGameState(GetWorld())))
	{
		const TArray<FDTRCharacterData>& CharacterList = GameState->GetCharacterListDataAsset()->CharacterList;

		CharacterThumbnail->SetBrushFromSoftTexture(CharacterList[CharacterDataIndex].Thumbnail);
	}
}

void UDTRWidgetCharacterEntry::OnCharacterButtonClicked()
{
	OnCharacterSelectedDelegate.ExecuteIfBound(CharacterDataIndex);
}