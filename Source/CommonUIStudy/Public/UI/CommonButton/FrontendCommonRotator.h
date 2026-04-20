// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonRotator.h"
#include "FrontendCommonRotator.generated.h"

/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class COMMONUISTUDY_API UFrontendCommonRotator : public UCommonRotator
{
	GENERATED_BODY()
public:
	void SetSlectedOptionByText(const FText& InText);
};
