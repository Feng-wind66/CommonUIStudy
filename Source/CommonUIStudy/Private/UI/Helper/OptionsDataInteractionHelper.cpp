// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Helper/OptionsDataInteractionHelper.h"
#include "DeveloperSettings/FrontendGameUserSettings.h"

FOptionsDataInteractionHelper::FOptionsDataInteractionHelper(const FString& InSetterOrGetterFuncPath)
	: CachedDynamicFuctionPath(InSetterOrGetterFuncPath)
{
	CachedWeakFrontendGameSettings = UFrontendGameUserSettings::GetUserSettings();
}

FString FOptionsDataInteractionHelper::GetDataValueAsString() const
{
	FString OutPath;
	PropertyPathHelpers::GetPropertyValueAsString(CachedWeakFrontendGameSettings.Get(), CachedDynamicFuctionPath, OutPath);
	return OutPath;
}

void FOptionsDataInteractionHelper::SetValueFromString(const FString& InString)
{
	PropertyPathHelpers::SetPropertyValueFromString(CachedWeakFrontendGameSettings.Get(), CachedDynamicFuctionPath, InString);
}
