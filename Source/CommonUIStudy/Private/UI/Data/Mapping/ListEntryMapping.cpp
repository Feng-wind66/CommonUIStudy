// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Data/Mapping/ListEntryMapping.h"
#include "UI/Data/ListData/ListDataObjectBase.h"

TSubclassOf<UListEntryBase> UListEntryMapping::FindEntryWidgetClassByDataObject(UListDataObjectBase* InDataObject)const
{
	check(InDataObject);
	for (UClass* ObjectClass = InDataObject->GetClass(); ObjectClass; ObjectClass = ObjectClass->GetSuperClass())
	{
		if (TSubclassOf<UListDataObjectBase>ListDataClass = TSubclassOf<UListDataObjectBase>(ObjectClass))
		{
			if (ListEntryMap.Contains(ListDataClass))
			{
				return ListEntryMap.FindRef(ListDataClass);
			}
		}
	}
	return TSubclassOf<UListEntryBase>();
}
