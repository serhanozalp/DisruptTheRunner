// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "DTRPlayerState.generated.h"

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API ADTRPlayerState : public APlayerState
{
	GENERATED_BODY()

public:

	ADTRPlayerState();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	void Server_SetReadyForTransition(uint8 InCharacterDataIndex);
	
	bool GetIsReadyForTransition() const { return bIsReadyForTransition; }
	uint8 GetCharacterDataIndex() const { return CharacterDataIndex; }
protected:

	virtual void CopyProperties(APlayerState* PlayerState) override;
private:
	
	UPROPERTY(BlueprintReadOnly, Replicated, meta = (AllowPrivateAccess = "true"))
	uint8 CharacterDataIndex = 0;

	UPROPERTY()
	bool bIsReadyForTransition = false;
};
