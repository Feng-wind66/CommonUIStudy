// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Data/ListData/ListDataObjectBase.h"
#include "DeveloperSettings/FrontendGameUserSettings.h"

void UListDataObjectBase::NotifyListDataModified(UListDataObjectBase* ModifiedData, EOptionsListDataModifyType ModifyReason)
{
	OnOptionsDataModify.Broadcast(ModifiedData, ModifyReason);
	if (bShouldApplySettingImmediately)
	{
		if (UFrontendGameUserSettings* UserSettings = UFrontendGameUserSettings::GetUserSettings())
		{
			UserSettings->ApplySettings(true);
		}
	}
}

void UListDataObjectBase::InitDataObject()
{
	OnDataObjectInitialized();
}
