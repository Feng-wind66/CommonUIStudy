// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "FrontendFunctionLibrary.generated.h"
class UActivatableWidgetBase;
/**
 * 
 */
UCLASS()
class COMMONUISTUDY_API UFrontendFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintPure, Category = "FrontendFuction")
	static TSoftClassPtr<UActivatableWidgetBase>GetWidgetSoftClassByTag(UPARAM(meta = (Categories = "Maple.UI.Widget"))FGameplayTag WidgetTag);
};
