// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Data/ListData/ListDataObjectString.h"

void UListDataObjectString::AddDynamicOptions(const FString& InString, const FText& InText)
{
	OptionsArray.Add(FStringOptionEntry(InString, InText));
	TextOptionsArray.Add(InText);
}

void UListDataObjectString::AdvanceToNextOption()
{
	if (OptionsArray.IsEmpty())return;
	CurrentOptionIndex = (CurrentOptionIndex + 1) % OptionsArray.Num();
	if (DynamicSetter)
	{
		DynamicSetter->SetValueFromString(OptionsArray[CurrentOptionIndex].InternalStringValue);
		NotifyListDataModified(this);
	}
}

void UListDataObjectString::BackToPreviousOption()
{
	if (OptionsArray.IsEmpty())return;
	CurrentOptionIndex = (CurrentOptionIndex - 1 + OptionsArray.Num()) % OptionsArray.Num();
	if (DynamicSetter)
	{
		DynamicSetter->SetValueFromString(OptionsArray[CurrentOptionIndex].InternalStringValue);
		NotifyListDataModified(this);
	}
}

void UListDataObjectString::OnDataObjectInitialized()
{
	if (DynamicGetter)
	{
		FString InString = DynamicGetter->GetDataValueAsString();
		if (!InString.IsEmpty())
		{
			CurrentOptionIndex = OptionsArray.IndexOfByPredicate(
				[InString](FStringOptionEntry OptionEntry)
			{
				return OptionEntry.InternalStringValue == InString;
			}
			);
		}
	}
}

//void UListDataObjectString::SetCurrentOptionByString(const FString& InString)
//{
//	int32 StringIndex=-1;
//	for (int i = 0; i < OptionsArray.Num();++i)
//	{
//		if (OptionsArray[i].InternalStringValue == InString)
//		{
//			StringIndex = i;
//			break;
//		}
//	}
//	if (StringIndex >= 0)
//	{
//		SetDataDisplayName(OptionsArray[StringIndex].DisplayText);
//	}
//	else
//	{
//		SetDataDisplayName(NSLOCTEXT("Options", "InvalidOption", "InvalidOption"));
//	}
//}
