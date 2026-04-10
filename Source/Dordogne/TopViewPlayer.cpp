#include "TopViewPlayer.h"

ATopViewPlayer::ATopViewPlayer()
{
	PrimaryActorTick.bCanEverTick = false;
	
	MoveAction = nullptr;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	
	CameraRotation = FRotator();
}

void ATopViewPlayer::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(MappingContext, 0);
	}
	
	TObjectPtr<APlayerCameraManager> CameraManager = PlayerController->PlayerCameraManager;
	if (CameraManager == nullptr)
		return;

	CameraRotation = CameraManager->GetCameraRotation();
}

void ATopViewPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (EnhancedInput == nullptr)
		return;

	EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATopViewPlayer::MoveInput);
	EnhancedInput->BindAction(MoveAction, ETriggerEvent::Completed, this, &ATopViewPlayer::ChangeCurrentCamera);
}

void ATopViewPlayer::MoveInput(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();

	CameraRotation.Pitch = 0.0f;
	CameraRotation.Roll = 0.0f;

	AddMovementInput(CameraRotation.RotateVector(FVector::ForwardVector), Input.Y);
	AddMovementInput(CameraRotation.RotateVector(FVector::RightVector), Input.X);
}

void ATopViewPlayer::ChangeCurrentCamera(const FInputActionValue& _)
{
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();

	TObjectPtr<APlayerCameraManager> CameraManager = PlayerController->PlayerCameraManager;
	if (CameraManager == nullptr)
		return;
	
	CameraRotation = CameraManager->GetCameraRotation();
}
