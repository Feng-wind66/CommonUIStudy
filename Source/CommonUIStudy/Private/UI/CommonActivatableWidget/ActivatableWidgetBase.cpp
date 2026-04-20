// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonActivatableWidget/ActivatableWidgetBase.h"
#include "Core/MPlayerController.h"

AMPlayerController* UActivatableWidgetBase::GetOwningFrontendController()
{
	if (!CachedWeakFrontendController.IsValid())
	{
		CachedWeakFrontendController=GetOwningPlayer<AMPlayerController>();
	}
	return CachedWeakFrontendController.Get();
}
