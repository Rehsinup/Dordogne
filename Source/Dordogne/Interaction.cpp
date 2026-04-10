#include "Interaction.h"


AInteraction::AInteraction()
{
	PrimaryActorTick.bCanEverTick = true;

	SavedActor = nullptr;
}

void AInteraction::BeginPlay()
{
	Super::BeginPlay();

	Controller = GetWorld()->GetFirstPlayerController();

	if (Controller != nullptr)
	{
		Controller->bShowMouseCursor = true;
	}
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(Controller->GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(MapingContext, 0);
	}
}

void AInteraction::Click(const FInputActionValue& _)
{
	if (SavedActor != nullptr)
	{
		IPointAndClickable::Execute_OnClick(SavedActor);
		bIsInteracting = true;
	}
}

void AInteraction::Release(const FInputActionValue& _)
{
	if (SavedActor != nullptr && bIsInteracting)
	{
		IPointAndClickable::Execute_OnRelease(SavedActor);
		bIsInteracting = false;
	}
}

void AInteraction::TraceFromMouse()
{
	if (Controller == nullptr)
		return;

	FVector MouseLocation = FVector();
	FVector MouseDirection = FVector();
	if (Controller->DeprojectMousePositionToWorld(MouseLocation, MouseDirection))
	{
		FHitResult Hit;
		FVector Start = MouseLocation;
		FVector End = MouseLocation + MouseDirection * 1000.0f;
		ECollisionChannel Channel(ECC_GameTraceChannel1);
		const FCollisionQueryParams TraceParams(FName(TEXT("")), false, GetOwner());
		
		if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, Channel, TraceParams))
		{
			AActor* HitActor = Hit.GetActor();
			if (HitActor != nullptr &&
				SavedActor != HitActor &&
				HitActor->GetClass()->ImplementsInterface(UPointAndClickable::StaticClass()))
			{
				UnHover();
				SavedActor = HitActor;
				IPointAndClickable::Execute_OnHover(HitActor);
			}
			else if (HitActor != nullptr && SavedActor != HitActor)
			{
				UnHover();
				SavedActor = nullptr;
			}
			else if (HitActor == nullptr && SavedActor != nullptr)
			{
				UnHover();
				SavedActor = nullptr;
			}
			DrawDebugSphere(GetWorld(), Hit.ImpactPoint, 1.0f, 16, FColor::Red);
		}
	}
}

void AInteraction::UnHover()
{
	if (SavedActor != nullptr)
		IPointAndClickable::Execute_OnUnhover(SavedActor);
	if (bIsInteracting)
	{
		IPointAndClickable::Execute_OnRelease(SavedActor);
		bIsInteracting = false;
	}
}

void AInteraction::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TraceFromMouse();
}

void AInteraction::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInput == nullptr)
		return;

	EnhancedInput->BindAction(ClickAction, ETriggerEvent::Started, this, &AInteraction::Click);
	EnhancedInput->BindAction(ClickAction, ETriggerEvent::Completed, this, &AInteraction::Release);
	
}

