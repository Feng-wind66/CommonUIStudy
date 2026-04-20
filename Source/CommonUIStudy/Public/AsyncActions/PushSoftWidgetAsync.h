// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "PushSoftWidgetAsync.generated.h"
class UActivatableWidgetBase;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPushSoftWidgetDelegate,UActivatableWidgetBase*, PushedWidget);
/**
 * 
 */
UCLASS()
class COMMONUISTUDY_API UPushSoftWidgetAsync : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
public:
	virtual void Activate() override;
	UPROPERTY(BlueprintAssignable)
	FOnPushSoftWidgetDelegate OnWidgetCreatedBeforePush;
	UPROPERTY(BlueprintAssignable)
	FOnPushSoftWidgetDelegate OnWidgetPushedToStack;
	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject", HidePin = "WorldContextObject", BlueprintInternalUseOnly = "true", DisplayName = "Push Soft Widget To Widget Stack"))
	static UPushSoftWidgetAsync* PushSoftWidgetAsync(const UObject* WorldContextObject,
		APlayerController* OwningPlayController, 
		TSoftClassPtr<UActivatableWidgetBase>InSoftWidgetClass,
		UPARAM(meta = (Categories = "Maple.UI.WidgetStack"))FGameplayTag InWidgetStackTag,
		bool bFocusOnNewlyPushedWidget = true);
private:
	TWeakObjectPtr<UWorld> CachedWeakOwningWorld;
	TWeakObjectPtr<APlayerController> CachedWeakOwningPC;
	TSoftClassPtr<UActivatableWidgetBase> CachedSoftWidgetClass;
	FGameplayTag CachedWidgetStackTag;
	bool bCachedFocusOnNewlyPushedWidget = false;
};
