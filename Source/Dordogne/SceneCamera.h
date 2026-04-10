// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include <Camera/CameraComponent.h>
#include <Components/BoxComponent.h>
#include "TopViewPlayer.h"
#include "SceneCamera.generated.h"

UCLASS()
class DORDOGNE_API ASceneCamera : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ASceneCamera();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
private:
	UFUNCTION()
	void ChangeCamera(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComponent,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	void ChangeCameraAfterFade();

	void EnableCamera(UCameraComponent* CameraComponent, bool bActivate);

private:
	UPROPERTY(meta = (AllowPrivateAccess = "true"))
	USceneComponent* Root;
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* Camera;
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = "true"))
	UBoxComponent* Trigger;
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = "true"))
	bool bDefaultCamera;
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = "true"))
	bool bFade;
	UPROPERTY(EditAnywhere, meta = (AllowPrivateAccess = "true"))
	float FadeDuration;

	FTimerHandle CameraFade;

	static UCameraComponent* ActiveCamera;
};
