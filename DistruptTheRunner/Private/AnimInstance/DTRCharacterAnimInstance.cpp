// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimInstance/DTRCharacterAnimInstance.h"

#include "Pawn/Character/DTRCharacter.h"

void UDTRCharacterAnimInstance::NativeInitializeAnimation()
{
	OwningCharacter = Cast<ADTRCharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();
	}
}

void UDTRCharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	if (!OwningCharacter || !OwningMovementComponent)
	{
		return;
	}

	GroundSpeed = OwningCharacter->GetVelocity().Size2D();
}
