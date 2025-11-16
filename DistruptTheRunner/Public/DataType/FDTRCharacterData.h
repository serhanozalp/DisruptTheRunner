#pragma once

#include "FDTRCharacterData.generated.h"

USTRUCT()
struct FDTRCharacterData
{
	GENERATED_BODY()

	//PROPERTY
	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<USkeletalMesh> SkeletalMesh;

	UPROPERTY(EditDefaultsOnly)
	TSoftObjectPtr<UTexture2D> Thumbnail;

	//METHOD
	FORCEINLINE bool IsValid() const
	{
		return !SkeletalMesh.IsNull() && !Thumbnail.IsNull();
	}
};
