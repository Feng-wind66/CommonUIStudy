// Fill out your copyright notice in the Description page of Project Settings.


#include "FunctionLibrary/FrontendFunctionLibrary.h"
#include "DeveloperSettings/FrontendUISettings.h"

TSoftClassPtr<UActivatableWidgetBase> UFrontendFunctionLibrary::GetWidgetSoftClassByTag(UPARAM(meta = (Categories = "Maple.UI.Widget"))FGameplayTag WidgetTag)
{
	const UFrontendUISettings* FrontendUISettings=GetDefault<UFrontendUISettings>();
	if (!IsValid(FrontendUISettings))return TSoftClassPtr<UActivatableWidgetBase>();
	checkf(FrontendUISettings->ActivatableWidgetMap.Contains(WidgetTag), TEXT("Can not find this tag:%s"), *WidgetTag.ToString());
	return FrontendUISettings->ActivatableWidgetMap.FindRef(WidgetTag);
}
