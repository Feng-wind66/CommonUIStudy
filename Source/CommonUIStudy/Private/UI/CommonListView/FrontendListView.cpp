// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonListView/FrontendListView.h"
#include "UI/Data/ListData/ListDataObjectBase.h"
#include "UI/Data/Mapping/ListEntryMapping.h"
#include "UI/CommonWidget/ListEntryBase.h"
#include "Editor/WidgetCompilerLog.h"

UUserWidget& UFrontendListView::OnGenerateEntryWidgetInternal(UObject* Item, TSubclassOf<UUserWidget> DesiredEntryClass, const TSharedRef<STableViewBase>& OwnerTable)
{
	if (IsDesignTime())
	{
		return Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);
	}
	if (TSubclassOf<UListEntryBase>ListEntryClass = ListEntryAsset->FindEntryWidgetClassByDataObject(CastChecked<UListDataObjectBase>(Item)))
	{
		return GenerateTypedEntry<UListEntryBase>(ListEntryClass, OwnerTable);
	}
	return Super::OnGenerateEntryWidgetInternal(Item, DesiredEntryClass, OwnerTable);
}

#if WITH_EDITOR	
void UFrontendListView::ValidateCompiledDefaults(IWidgetCompilerLog& CompileLog) const
{
	Super::ValidateCompiledDefaults(CompileLog);
	if (!IsValid(ListEntryAsset))
	{
		CompileLog.Error(FText::FromString(TEXT("ListEntryAsset is not valid")));
	}
}
#endif
