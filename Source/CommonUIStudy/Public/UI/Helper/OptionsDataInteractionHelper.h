// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PropertyPathHelpers.h"

class UFrontendGameUserSettings;
/**
 * 
 */
class COMMONUISTUDY_API FOptionsDataInteractionHelper
{
public:
	FOptionsDataInteractionHelper(const FString& InSetterOrGetterFuncPath);
	FString GetDataValueAsString() const;
	void SetValueFromString(const FString&InString);
private:
	FCachedPropertyPath CachedDynamicFuctionPath;
	TWeakObjectPtr<UFrontendGameUserSettings>CachedWeakFrontendGameSettings;
};
