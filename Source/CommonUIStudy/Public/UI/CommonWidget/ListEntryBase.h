// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include"Enums/FrontendEnums.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "ListEntryBase.generated.h"

class UCommonTextBlock;
class UListDataObjectBase;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class COMMONUISTUDY_API UListEntryBase : public UCommonUserWidget,public IUserObjectListEntry
{
	GENERATED_BODY()
protected:
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject)override;
	virtual void OnOwningListDataObjectSet(UListDataObjectBase *InListDataObject);
	virtual void OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyType ModifyReason) {};
private:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidgetOptional,AllowPrivateAccess="true"))
	TObjectPtr<UCommonTextBlock>SettingDisplayName;
};
