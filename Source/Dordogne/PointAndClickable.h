#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PointAndClickable.generated.h"

/**
 * 
 */
UINTERFACE(MinimalAPI)
class UPointAndClickable : public UInterface
{
	GENERATED_BODY()
};

class DORDOGNE_API IPointAndClickable
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OnClick();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OnRelease();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OnHover();
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OnUnhover();
};