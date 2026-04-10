#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "PointAndClickable.h"
#include "Interaction.generated.h"

UCLASS()
class DORDOGNE_API AInteraction : public APawn
{
	GENERATED_BODY()

public:
	AInteraction();

protected:
	virtual void BeginPlay() override;

	//function
private:
	void Click(const FInputActionValue& _);
	void Release(const FInputActionValue& _);

	void TraceFromMouse();
	void UnHover();
	
public:
	virtual void Tick(float DeltaTime) override;
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	//variable
private:
	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = "true"))
	UInputAction* ClickAction;
	UPROPERTY(EditDefaultsOnly, meta = (AllowPrivateAccess = "true"))
	UInputMappingContext* MapingContext;

	APlayerController* Controller;
	AActor* SavedActor;
	bool bIsInteracting;
public:
};
