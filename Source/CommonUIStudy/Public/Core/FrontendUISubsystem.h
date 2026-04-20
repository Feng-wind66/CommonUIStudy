// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include"Enums/FrontendEnums.h"
#include "FrontendUISubsystem.generated.h"
class UPrimaryLayout;
class UActivatableWidgetBase;
class UFrontendCommonButtonBase;
struct FGameplayTag;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnButtonDescriptionTextUpdateDelegate, UFrontendCommonButtonBase*, BrocastingButton,FText, DescriptionText);
/**
 * 
 */
enum class EAsyncPushWidgetState : uint8
{
	EAPWS_OnCreatedBeforePush,
	EAPWS_AfterPush
};
UCLASS()
class COMMONUISTUDY_API UFrontendUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	static UFrontendUISubsystem* Get(const UObject* WorldContextObject);
	virtual bool ShouldCreateSubsystem(UObject*Outer)const override;
	UPROPERTY(BlueprintAssignable)
	FOnButtonDescriptionTextUpdateDelegate OnButtonDescriptionTextUpdate;
	UFUNCTION(BlueprintCallable)
	void RegisterCreatedPrimaryLayoutWidget(UPrimaryLayout* InCreated);
	void PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag, TSoftClassPtr<UActivatableWidgetBase> InSoftWidgetClass, TFunction<void(EAsyncPushWidgetState, UActivatableWidgetBase*)> AysncPushStateCallback);
	void PushConfirmScreenToModalStackAsync(EConfirmScreenType InScreenType, const FText& InScreenTitle, const FText& InScreenMsg, TFunction<void(EConfirmButtonType)> ButtonClickedCallback);
private:
	TObjectPtr<UPrimaryLayout>CreatedPrimaryLayout;
};
