// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DeveloperSettings.h"
#include "FrontendUISettings.generated.h"
class UActivatableWidgetBase;
/**
 * 
 */
UCLASS(Config = Game, defaultconfig, meta = (DisplayName = "Frontend UI Settings"))
class COMMONUISTUDY_API UFrontendUISettings : public UDeveloperSettings
{
	GENERATED_BODY()
public:
	UPROPERTY(Config, EditAnywhere, Category = "Widget Refence", meta = (ForceInlineRow,Categories= "Maple.UI.Widget"))
	TMap<FGameplayTag, TSoftClassPtr<UActivatableWidgetBase>>ActivatableWidgetMap;
};
