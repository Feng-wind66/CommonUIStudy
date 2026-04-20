// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Data/ListData/ListDataObjectBase.h"
#include "UI/Helper/OptionsDataInteractionHelper.h"
#include "ListDataObjectValue.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class COMMONUISTUDY_API UListDataObjectValue : public UListDataObjectBase
{
	GENERATED_BODY()
public:
	void SetDynamicGetter(const TSharedPtr<FOptionsDataInteractionHelper>& InDynamicGetter) { DynamicGetter = InDynamicGetter; }
	void SetDynamicSetter(const TSharedPtr<FOptionsDataInteractionHelper>& InDynamicSetter) { DynamicSetter = InDynamicSetter; }
protected:
	TSharedPtr<FOptionsDataInteractionHelper>DynamicGetter;
	TSharedPtr<FOptionsDataInteractionHelper>DynamicSetter;
};
