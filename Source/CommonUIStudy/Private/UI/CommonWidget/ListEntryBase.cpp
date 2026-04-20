// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonWidget/ListEntryBase.h"
#include "CommonTextBlock.h"
#include "UI/Data/ListData/ListDataObjectBase.h"

void UListEntryBase::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	SetVisibility(ESlateVisibility::Visible);
	OnOwningListDataObjectSet(CastChecked<UListDataObjectBase>(ListItemObject));
}

void UListEntryBase::OnOwningListDataObjectSet(UListDataObjectBase* InListDataObject)
{
	if (IsValid(SettingDisplayName))
	{
		SettingDisplayName->SetText(InListDataObject->GetDataDisplayName());
	}
	if (!InListDataObject->OnOptionsDataModify.IsBoundToObject(this))
	{
		InListDataObject->OnOptionsDataModify.AddUObject(this, &UListEntryBase::OnOwningListDataObjectModified);
	}
}
