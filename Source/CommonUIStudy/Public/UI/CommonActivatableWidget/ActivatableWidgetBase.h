// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "ActivatableWidgetBase.generated.h"
class AMPlayerController;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class COMMONUISTUDY_API UActivatableWidgetBase : public UCommonActivatableWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure)
	AMPlayerController* GetOwningFrontendController();
private:
	TWeakObjectPtr<AMPlayerController>CachedWeakFrontendController;
};
