// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/Character.h"
#include "DTRCharacter.generated.h"

struct FDTRCharacterData;
class UInputAction;
class UInputMappingContext;
class UCameraComponent;
class USpringArmComponent;
class UMotionWarpingComponent;

UCLASS(Abstract)
class DISTRUPTTHERUNNER_API ADTRCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	
	ADTRCharacter();
	virtual void NotifyControllerChanged() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	void Server_Initialize(const FDTRCharacterData& CharacterData);
private:
	//PROPERTY
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> SpringArmComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> CameraComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComponent;

	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> MappingContext;

	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(ReplicatedUsing = OnRep_SkeletalMeshUpdate)
	TSoftObjectPtr<USkeletalMesh> SkeletalMeshToApply;

	//METHOD
	void OnMoveAction(const FInputActionValue& InputActionValue);
	void OnLookAction(const FInputActionValue& InputActionValue);

	UFUNCTION()
	void OnRep_SkeletalMeshUpdate();
};
