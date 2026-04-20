// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Enums/FrontendEnums.h"
#include "ListDataObjectBase.generated.h"

#define LIST_DATA_ACCESSOR(PropertyType,PropertyName)\
FORCEINLINE PropertyType Get##PropertyName()const{return PropertyName;}\
FORCEINLINE void Set##PropertyName(PropertyType In##PropertyName){PropertyName=In##PropertyName;}
/**
 * 
 */
UCLASS(Abstract)
class COMMONUISTUDY_API UListDataObjectBase : public UObject
{
	GENERATED_BODY()
public:
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnOptionsDataModifyDelegate, UListDataObjectBase*, EOptionsListDataModifyType);
	FOnOptionsDataModifyDelegate OnOptionsDataModify;
	LIST_DATA_ACCESSOR(FName, DataID);
	LIST_DATA_ACCESSOR(FText, DataDisplayName);
	LIST_DATA_ACCESSOR(FText, DescriptionRichText);
	LIST_DATA_ACCESSOR(FText, DisabledRichText);
	LIST_DATA_ACCESSOR(TSoftObjectPtr<UTexture2D>, SoftDescriptionImage);
	LIST_DATA_ACCESSOR(UListDataObjectBase*, ParentData);
	virtual void GetAllChildListData(TArray<UListDataObjectBase*>& OutChildData) const{}
	virtual bool HasAnyChildListData() const { return false; }
	virtual void NotifyListDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyType ModifyReason=EOptionsListDataModifyType::EOLDMT_DrectlyModified);
	void InitDataObject();
	FORCEINLINE void SetShouldApplySettingImmediately(bool bInShouldApply) { bShouldApplySettingImmediately = bInShouldApply; }
protected:
	virtual void OnDataObjectInitialized() {};
private:
	FName DataID;
	FText DataDisplayName;
	FText DescriptionRichText;
	FText DisabledRichText;
	TSoftObjectPtr<UTexture2D> SoftDescriptionImage;
	UPROPERTY(Transient)
	TObjectPtr<UListDataObjectBase>ParentData;
	bool bShouldApplySettingImmediately = false;
};
