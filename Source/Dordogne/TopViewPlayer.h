#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "TopViewPlayer.generated.h"

struct FInputActionValue;

UCLASS()
class DORDOGNE_API ATopViewPlayer : public ACharacter
{
	GENERATED_BODY()
public:
	ATopViewPlayer();
	
protected:
	virtual void BeginPlay() override;

public:	
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	void MoveInput(const FInputActionValue& Value);
	void ChangeCurrentCamera(const FInputActionValue& _);

private:

	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = "true"), Category = "Input")
	UInputAction* MoveAction;
	
	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = "true"), Category = "Input")
	UInputMappingContext* MappingContext;

	FRotator CameraRotation;
};
