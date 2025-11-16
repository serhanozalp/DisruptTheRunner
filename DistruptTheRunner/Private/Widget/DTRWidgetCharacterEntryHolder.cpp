// Fill out your copyright notice in the Description page of Project Settings.


#include "Widget/DTRWidgetCharacterEntryHolder.h"
#include "Pawn/Character/DTRCharacter.h"
#include "Components/Button.h"
#include "Components/WrapBox.h"
#include "DataAsset/DataAsset_CharacterList.h"
#include "DataType/FDTRCharacterData.h"
#include "Framework/DTRGameState.h"
#include "Framework/DTRPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Widget/DTRWidgetCharacterEntry.h"

void UDTRWidgetCharacterEntryHolder::NativeConstruct()
{
	ReadyButton->OnClicked.AddDynamic(this, &ThisClass::OnReadyButtonClicked);

	CachedGameState = CastChecked<ADTRGameState>(UGameplayStatics::GetGameState(GetWorld()));
	UICharacter = CastChecked<ADTRCharacter>(UGameplayStatics::GetActorOfClass(GetWorld(), ADTRCharacter::StaticClass()));
	
	const TArray<FDTRCharacterData>& CharacterList = CachedGameState->GetCharacterListDataAsset()->CharacterList;
	if (UICharacter.IsValid())
	{
		UICharacter->GetMesh()->SetSkeletalMesh(CharacterList[0].SkeletalMesh.LoadSynchronous());
	}
	
	for (int i = 0; i < CharacterList.Num(); i++)
	{
		if (!CharacterList[i].IsValid())
		{
			continue;
		}

		UDTRWidgetCharacterEntry* CharacterEntryWidget = CreateWidget<UDTRWidgetCharacterEntry>(this, CharacterEntryWidgetClass);
		CharacterEntryWidget->InitializeWithCharacterDataIndex(i);
		CharacterEntryWidget->OnCharacterSelectedDelegate.BindUObject(this, &ThisClass::OnCharacterSelected);
		CharacterEntryHolder->AddChildToWrapBox(CharacterEntryWidget);
	}
}

void UDTRWidgetCharacterEntryHolder::OnCharacterSelected(uint8 CharacterDataIndex)
{
	if (!CachedGameState.IsValid() || !UICharacter.IsValid())
	{
		return;
	}
	
	const TArray<FDTRCharacterData>& CharacterList = CachedGameState->GetCharacterListDataAsset()->CharacterList;
	UICharacter->GetMesh()->SetSkeletalMesh(CharacterList[CharacterDataIndex].SkeletalMesh.LoadSynchronous());
	
	SelectedCharacterDataIndex = CharacterDataIndex;
}

void UDTRWidgetCharacterEntryHolder::OnReadyButtonClicked()
{
	if (ADTRPlayerController* DTRPlayerController = GetOwningPlayer<ADTRPlayerController>())
	{
		DTRPlayerController->ServerRPC_SetPlayerReadyForTransition(SelectedCharacterDataIndex);
	}
}
