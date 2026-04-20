// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/CommonActivatableWidget/ActivatableWidgetBase.h"
#include"Enums/FrontendEnums.h"
#include "ConfirmScreen.generated.h"

class UCommonTextBlock;
class UDynamicEntryBox;
/**
 * 
 */
USTRUCT(BlueprintType)
struct  FConfirmScreenButtonInfo
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FText ButtonDisplayText;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EConfirmButtonType ConfirmButtonType;
};
UCLASS()
class COMMONUISTUDY_API UConfirmScreenInfoObject : public UObject
{
	GENERATED_BODY()
public:
	static UConfirmScreenInfoObject* CreateConfirmScreenByEnum(const FText& InScreenTitle, const FText& InScreenMsg, EConfirmScreenType ConfirmScreenType);
	//static UConfirmScreenInfoObject* CreateConfirmScreenCustomButtonInfo(const FText& InScreenTitle, const FText& InScreenMsg,const TArray<FConfirmScreenButtonInfo>&ConfirmScreenButtonInfos);
	UPROPERTY(Transient, BlueprintReadOnly)
	FText ScreenTitle;
	UPROPERTY(Transient, BlueprintReadOnly)
	FText ScreenMessage;
	UPROPERTY(Transient, BlueprintReadOnly)
	TArray<FConfirmScreenButtonInfo>ConfirmScreenButtonInfos;
	UFUNCTION(BlueprintCallable)
	void AddButtonInfo(const FText& ButtonDisplayText, EConfirmButtonType ButtonType);
};
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class COMMONUISTUDY_API UConfirmScreen : public UActivatableWidgetBase
{
	GENERATED_BODY()
public:
	virtual UWidget* NativeGetDesiredFocusTarget()const override;
	virtual void NativeOnDeactivated() override;
	void InitConfirmScreen(UConfirmScreenInfoObject* InScreenInfoObject, TFunction<void(EConfirmButtonType)> ClickedButtonCallback);
private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock>Title;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock>Message;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UDynamicEntryBox>Buttons;
	TFunction<void(EConfirmButtonType)> CachedResultCallback;
	bool bHasMadeChoice = false;
};
