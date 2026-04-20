// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonActivatableWidget/OptionsScreen.h"
#include "Input/CommonUIInputTypes.h"
#include "UI/CommonTabList/FrontendTabListWidgetBase.h"
#include "UI/Data/ListData/ListDataObjectCollection.h"
#include "UI/CommonListView/FrontendListView.h"
#include "UI/Data/RegistryData/OptionsDataRegistry.h"
#include "DeveloperSettings/FrontendGameUserSettings.h"
#include "ICommonInputModule.h"

void UOptionsScreen::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (!ResetAction.IsNull())
	{
		RegisterUIActionBinding(
			FBindUIActionArgs(
				ResetAction,
				true,
				FSimpleDelegate::CreateUObject(this, &UOptionsScreen::OnResetBoundActionTriggered)
			)
		);
	} 
	FDataTableRowHandle BackActionRowHandle = ICommonInputModule::GetSettings().GetDefaultBackAction();
	if (!BackActionRowHandle.IsNull())
	{
		RegisterUIActionBinding(
			FBindUIActionArgs(
				BackActionRowHandle,
				true,
				FSimpleDelegate::CreateUObject(this, &UOptionsScreen::OnBackBoundActionTriggered)
			)
		);
	}
	OptionsTabs->OnTabSelected.AddUniqueDynamic(this, &UOptionsScreen::OnOptionsTabSelected);
	CommonListView->OnItemIsHoveredChanged().AddUObject(this, &UOptionsScreen::OnItemIsHoveredChanged);
	CommonListView->OnItemSelectionChanged().AddUObject(this, &UOptionsScreen::OnItemSelectionChanged);
}

void UOptionsScreen::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	if (UFrontendGameUserSettings*UserSettings = UFrontendGameUserSettings::GetUserSettings())
	{
		UserSettings->ApplySettings(true);
	}
}

void UOptionsScreen::NativeOnActivated()
{
	Super::NativeOnActivated();
	for (auto TabCollection : GetOrCreatOptionsDataRegistry()->GetRegisteredOptionsTabCollections())
	{
		if (!IsValid(TabCollection))continue;
		const FName TabID = TabCollection->GetDataID();
		if (OptionsTabs->GetTabButtonBaseByID(TabID))continue;
		OptionsTabs->RequestRegisterTab(TabID, TabCollection->GetDataDisplayName());
	}
}

void UOptionsScreen::OnResetBoundActionTriggered()
{
	GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red, FString("Reset"));
}

void UOptionsScreen::OnBackBoundActionTriggered()
{
	DeactivateWidget();
}

void UOptionsScreen::OnOptionsTabSelected(FName TabId)
{
	TArray<UListDataObjectBase*>ListSorces = GetOrCreatOptionsDataRegistry()->GetListSorceItemBySelectedTabID(TabId);
	CommonListView->SetListItems(ListSorces);
	CommonListView->RequestRefresh();
	if (CommonListView->GetNumItems() > 0)
	{
		CommonListView->SetSelectedItem(0);
		CommonListView->NavigateToIndex(0);
	}
}

void UOptionsScreen::OnItemIsHoveredChanged(UObject* InItem, bool IsHover)
{
	if (IsHover)
	{
		if (Cast<UListDataObjectBase>(InItem))
		GEngine->AddOnScreenDebugMessage(-1,3.f,FColor::Red,CastChecked<UListDataObjectBase>(InItem)->GetDataDisplayName().ToString());
	}
	else
	{
		if (Cast<UListDataObjectBase>(InItem))
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, CastChecked<UListDataObjectBase>(InItem)->GetDataDisplayName().ToString());
	}
}

void UOptionsScreen::OnItemSelectionChanged(UObject* InItem)
{
	if(Cast<UListDataObjectBase>(InItem))
	GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Blue, CastChecked<UListDataObjectBase>(InItem)->GetDataDisplayName().ToString());
}

UOptionsDataRegistry* UOptionsScreen::GetOrCreatOptionsDataRegistry()
{
	if (!IsValid(CreatedOptionsDataRegistry))
	{
		CreatedOptionsDataRegistry = NewObject<UOptionsDataRegistry>();
		CreatedOptionsDataRegistry->InitOptionsDataRegistry(GetOwningLocalPlayer());
	}
	return CreatedOptionsDataRegistry;
}
