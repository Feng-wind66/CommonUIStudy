// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/CommonWidget/ListEntryBase.h"
#include "ListEntryString.generated.h"

class UFrontendCommonRotator;
class UFrontendCommonButtonBase;
class UListDataObjectString;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class COMMONUISTUDY_API UListEntryString : public UListEntryBase
{
	GENERATED_BODY()
protected:
	virtual void OnOwningListDataObjectSet(UListDataObjectBase* InListDataObject)override;
	virtual void NativeOnInitialized()override;
	UFUNCTION()
	void OnPreviousButtonClicked();
	UFUNCTION()
	void OnNextOptionButtonClicked();
	void OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyType ModifyReason)override;
private:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	TObjectPtr<UFrontendCommonButtonBase>PreviousButton;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	TObjectPtr<UFrontendCommonRotator>RotatorOptions;
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget, AllowPrivateAccess = "true"))
	TObjectPtr<UFrontendCommonButtonBase>NextButton;
	UPROPERTY(Transient)
	TObjectPtr<UListDataObjectString>CachedListStringData;
};
