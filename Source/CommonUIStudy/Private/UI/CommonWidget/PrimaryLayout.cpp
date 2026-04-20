// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonWidget/PrimaryLayout.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "CommonActivatableWidget.h"

UCommonActivatableWidgetContainerBase* UPrimaryLayout::FindWidgetStackByTag(const FGameplayTag& WidgetStackTag) const
{
	checkf(RegistedWidgetStackMap.Contains(WidgetStackTag), TEXT("Can not find widgetstack%s"), *WidgetStackTag.ToString());
	return RegistedWidgetStackMap.FindRef(WidgetStackTag);
}

void UPrimaryLayout::RegisterWidgetStack(UPARAM(meta = (Categories = "Maple.UI.WidgetStack"))FGameplayTag WidgetStackTag, UCommonActivatableWidgetContainerBase* WidgetStack)
{
	if (IsDesignTime() || RegistedWidgetStackMap.Contains(WidgetStackTag))return;
	RegistedWidgetStackMap.Add(WidgetStackTag, WidgetStack);
}//蓝图中在初始的时候注册了那4个widget

