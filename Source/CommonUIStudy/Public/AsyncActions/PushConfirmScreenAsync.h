// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include"Enums/FrontendEnums.h"
#include "PushConfirmScreenAsync.generated.h"
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnConfirmScreenButtonClickedDelegate, EConfirmButtonType, ClickedButtonType);
/**
 * 
 */
UCLASS()
class COMMONUISTUDY_API UPushConfirmScreenAsync : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
public:
	virtual void Activate() override;
	UPROPERTY(BlueprintAssignable)
	FOnConfirmScreenButtonClickedDelegate OnConfirmScreenButtonClicked;
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject", HidePin = "WorldContextObject", BlueprintInternalUseOnly = "true", DisplayName = "Show Confirm Screen"))
	static UPushConfirmScreenAsync* PushConfirmScreenAsync(const UObject* WorldContextObject,
		EConfirmScreenType ConfirmScreenType,
		FText ConfirmScreenTitle,
		FText ConfirmScreenMessage);
private:
	TWeakObjectPtr<UWorld>CacheWeakWorld;
	FText CacheConfirmScreenTitle;
	FText CacheConfirmScreenMessage;
	EConfirmScreenType CacheConfirmScreenType;
};
