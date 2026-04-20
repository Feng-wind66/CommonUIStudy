// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonWidget/ListEntryString.h"
#include "UI/CommonButton/FrontendCommonRotator.h"
#include "UI/CommonButton/FrontendCommonButtonBase.h"
#include "UI/Data/ListData/ListDataObjectString.h"
#include "UI/CommonButton/FrontendCommonButtonBase.h"

void UListEntryString::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	PreviousButton->OnClicked().AddUObject(this, &UListEntryString::OnPreviousButtonClicked);
	NextButton->OnClicked().AddUObject(this, &UListEntryString::OnNextOptionButtonClicked);
}

void UListEntryString::OnPreviousButtonClicked()
{
	if (IsValid(CachedListStringData))
	{
		CachedListStringData->BackToPreviousOption();
	}
}

void UListEntryString::OnNextOptionButtonClicked()
{
	if (IsValid(CachedListStringData))
	{
		CachedListStringData->AdvanceToNextOption();
	}
}

void UListEntryString::OnOwningListDataObjectModified(UListDataObjectBase* OwningModifiedData, EOptionsListDataModifyType ModifyReason)
{
	if (IsValid(CachedListStringData))
	{
		RotatorOptions->SetSlectedOptionByText(CachedListStringData->GetCurrentOptionText());
	}
}

void UListEntryString::OnOwningListDataObjectSet(UListDataObjectBase* InListDataObject)
{
	Super::OnOwningListDataObjectSet(InListDataObject);
	CachedListStringData = CastChecked<UListDataObjectString>(InListDataObject);
	RotatorOptions->PopulateTextLabels(CachedListStringData->GetOptionsTextArray());
	RotatorOptions->SetSlectedOptionByText(CachedListStringData->GetCurrentOptionText());
}

