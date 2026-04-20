// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonButton/FrontendCommonButtonBase.h"
#include "Core/FrontendUISubsystem.h"
#include "CommonTextBlock.h"

void UFrontendCommonButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();
	SetButtonText(ButtonDispalyText);
}

void UFrontendCommonButtonBase::NativeOnCurrentTextStyleChanged()
{
	Super::NativeOnCurrentTextStyleChanged();
	if (IsValid(CommonTextBlock)&&GetCurrentTextStyleClass())
	{
		CommonTextBlock->SetStyle(GetCurrentTextStyleClass());
	}
}

void UFrontendCommonButtonBase::NativeOnHovered()
{
	Super::NativeOnHovered();
	if (ButtonDescriptionText.IsEmpty())return;
	if (UFrontendUISubsystem* FrontendUISystem = UFrontendUISubsystem::Get(this))
	{
		FrontendUISystem->OnButtonDescriptionTextUpdate.Broadcast(this, ButtonDescriptionText);
	}
}

void UFrontendCommonButtonBase::NativeOnUnhovered()
{
	Super::NativeOnUnhovered();
	if (UFrontendUISubsystem* FrontendUISystem = UFrontendUISubsystem::Get(this))
	{
		FrontendUISystem->OnButtonDescriptionTextUpdate.Broadcast(this, FText::GetEmpty());
	}
}

void UFrontendCommonButtonBase::SetButtonText(FText InText)
{
	if (!InText.IsEmpty() && IsValid(CommonTextBlock))
	{
		CommonTextBlock->SetText(bUserUpperCaseForButtonText ? InText.ToUpper() : InText);
	}
}
