// Fill out your copyright notice in the Description page of Project Settings.


#include "DeveloperSettings/FrontendGameUserSettings.h"

UFrontendGameUserSettings* UFrontendGameUserSettings::GetUserSettings()
{
	if (IsValid(GEngine))
	{
		return CastChecked<UFrontendGameUserSettings>(GEngine->GetGameUserSettings());
	}
	return nullptr;
}
