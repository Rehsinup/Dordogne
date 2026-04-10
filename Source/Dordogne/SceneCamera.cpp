#include "SceneCamera.h"

UCameraComponent* ASceneCamera::ActiveCamera = nullptr;

ASceneCamera::ASceneCamera()
{
	PrimaryActorTick.bCanEverTick = false;

	bDefaultCamera = false;
	bFade = false;
	FadeDuration = 1.0f;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(Root);
	Camera->SetActive(false);

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	Trigger->SetupAttachment(Root);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ASceneCamera::ChangeCamera);
}

// Called when the game starts or when spawned
void ASceneCamera::BeginPlay()
{
	Super::BeginPlay();
	
	if (bDefaultCamera)
	{
		EnableCamera(Camera, true);

		APlayerController* Controller = GetWorld()->GetFirstPlayerController();
		if (Controller != nullptr)
			Controller->SetViewTarget(this);
	}
}

void ASceneCamera::ChangeCamera(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComponent, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ASceneCamera::ActiveCamera == nullptr)
		UE_LOG(LogTemp, Warning, TEXT("Null"));

	if (ASceneCamera::ActiveCamera == Camera)
		return;

	APlayerController* Controller = GetWorld()->GetFirstPlayerController();
	if (Controller == nullptr)
		return;

	if (Cast<ATopViewPlayer>(Controller->GetCharacter()) != OtherActor)
		return;

	if (bFade)
	{
		TObjectPtr<APlayerCameraManager> CameraManager = Controller->PlayerCameraManager;
		if (CameraManager == nullptr)
			return;

		CameraManager->StartCameraFade(0.0f, 1.0f, FadeDuration, FLinearColor::Black, false, true);
		GetWorldTimerManager().SetTimer(CameraFade, this, &ASceneCamera::ChangeCameraAfterFade, FadeDuration + 1.0f, false);
	}
	else
	{
		EnableCamera(ASceneCamera::ActiveCamera, false);
		EnableCamera(Camera, true);
		Controller->SetViewTarget(this);
	}
}

void ASceneCamera::ChangeCameraAfterFade()
{
	APlayerController* Controller = GetWorld()->GetFirstPlayerController();
	if (Controller == nullptr)
		return;

	EnableCamera(ASceneCamera::ActiveCamera, false);
	EnableCamera(Camera, true);
	Controller->SetViewTarget(this);

	TObjectPtr<APlayerCameraManager> CameraManager = Controller->PlayerCameraManager;
	if (CameraManager == nullptr)
		return;

	CameraManager->StartCameraFade(1.0f, 0.0f, FadeDuration, FLinearColor::Black, false, true);
}

void ASceneCamera::EnableCamera(UCameraComponent* CameraComponent, bool bActivate)
{
	if (CameraComponent == nullptr)
		return;

	if (bActivate && !CameraComponent->IsActive())
	{
		CameraComponent->SetActive(true);
		ASceneCamera::ActiveCamera = CameraComponent;
	}
	else if (!bActivate && CameraComponent->IsActive())
	{
		CameraComponent->SetActive(false);
		ASceneCamera::ActiveCamera = nullptr;
	}
}