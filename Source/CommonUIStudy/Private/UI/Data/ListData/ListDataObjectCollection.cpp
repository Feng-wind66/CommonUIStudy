// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Data/ListData/ListDataObjectCollection.h"

void UListDataObjectCollection::AddChildListData(UListDataObjectBase* InChlidListData)
{
	if (!IsValid(InChlidListData))return;
	InChlidListData->InitDataObject();
	InChlidListData->SetParentData(this);
	ChildListDataArray.Add(InChlidListData);
}

void UListDataObjectCollection::GetAllChildListData(TArray<UListDataObjectBase*>& OutChildData) const
{
	OutChildData.Append(ChildListDataArray);
}

bool UListDataObjectCollection::HasAnyChildListData() const
{
	return !ChildListDataArray.IsEmpty();
}
