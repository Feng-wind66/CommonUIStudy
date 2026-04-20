// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonActivatableWidget/ConfirmScreen.h"
#include "CommonTextBlock.h"
#include "UI/CommonButton/FrontendCommonButtonBase.h"
#include "ICommonInputModule.h"
#include "Components/DynamicEntryBox.h"

UConfirmScreenInfoObject* UConfirmScreenInfoObject::CreateConfirmScreenByEnum(const FText& InScreenTitle, const FText& InScreenMsg, EConfirmScreenType ConfirmScreenType)
{
	UConfirmScreenInfoObject* ConfirmScreenInfoObject = NewObject<UConfirmScreenInfoObject>();
	if (IsValid(ConfirmScreenInfoObject))
	{
		ConfirmScreenInfoObject->ScreenTitle = InScreenTitle;
		ConfirmScreenInfoObject->ScreenMessage = InScreenMsg;
		switch (ConfirmScreenType)
		{
		case EConfirmScreenType::ECST_OK:
		{
			ConfirmScreenInfoObject->AddButtonInfo(NSLOCTEXT("ConfirmScreenUI", "Btn_Confirm", "Confirm"),EConfirmButtonType::ECBT_Closed);
		}
			break;
		case EConfirmScreenType::ECST_YesNo:
		{
			ConfirmScreenInfoObject->AddButtonInfo(NSLOCTEXT("ConfirmScreenUI", "Btn_Yes", "Yes"), EConfirmButtonType::ECBT_Confirmed);
			ConfirmScreenInfoObject->AddButtonInfo(NSLOCTEXT("ConfirmScreenUI", "Btn_No", "No"), EConfirmButtonType::ECBT_Cancelled);
		}
			break;
		case EConfirmScreenType::ECST_OkCancel:
		{
			ConfirmScreenInfoObject->AddButtonInfo(NSLOCTEXT("ConfirmScreenUI", "Btn_OK", "OK"), EConfirmButtonType::ECBT_Confirmed);
			ConfirmScreenInfoObject->AddButtonInfo(NSLOCTEXT("ConfirmScreenUI", "Btn_Cancel", "Cancel"), EConfirmButtonType::ECBT_Cancelled);
		}
			break;
		}
	}
	return ConfirmScreenInfoObject;
}

void UConfirmScreenInfoObject::AddButtonInfo(const FText& ButtonDisplayText, EConfirmButtonType ButtonType)
{
	FConfirmScreenButtonInfo ButtonInfo;
	ButtonInfo.ButtonDisplayText = ButtonDisplayText;
	ButtonInfo.ConfirmButtonType = ButtonType;
	ConfirmScreenButtonInfos.Add(ButtonInfo);
}

void UConfirmScreen::InitConfirmScreen(UConfirmScreenInfoObject* InScreenInfoObject, TFunction<void(EConfirmButtonType)> ClickedButtonCallback)
{
	if (!IsValid(InScreenInfoObject) || !IsValid(Title) || !IsValid(Message) || !IsValid(Buttons))return;
	Title->SetText(InScreenInfoObject->ScreenTitle);
	Message->SetText(InScreenInfoObject->ScreenMessage);
	if (Buttons->GetNumEntries() != 0)
	{
		Buttons->Reset<UFrontendCommonButtonBase>(
			[](UFrontendCommonButtonBase& ActivatableButton)
		{
			ActivatableButton.OnClicked().Clear();
		}
		);
	}
	bHasMadeChoice = false;
	CachedResultCallback = ClickedButtonCallback;
	check(!InScreenInfoObject->ConfirmScreenButtonInfos.IsEmpty());
	for (const FConfirmScreenButtonInfo& ConfirmScreenButtonInfo :InScreenInfoObject->ConfirmScreenButtonInfos)
	{
		FDataTableRowHandle InputActionRowHandle=ICommonInputModule::GetSettings().GetDefaultBackAction();
		UFrontendCommonButtonBase* AddedButton=Buttons->CreateEntry<UFrontendCommonButtonBase>();
		if (IsValid(AddedButton))
		{
			if (!InputActionRowHandle.IsNull() && (ConfirmScreenButtonInfo.ConfirmButtonType == EConfirmButtonType::ECBT_Cancelled || ConfirmScreenButtonInfo.ConfirmButtonType == EConfirmButtonType::ECBT_Closed))
			{
				AddedButton->SetTriggeringInputAction(InputActionRowHandle);
			}
			AddedButton->SetButtonText(ConfirmScreenButtonInfo.ButtonDisplayText);
			AddedButton->OnClicked().AddLambda(
				[ClickedButtonCallback, ConfirmScreenButtonInfo,this]()
			{
				bHasMadeChoice = true;
				ClickedButtonCallback(ConfirmScreenButtonInfo.ConfirmButtonType);
				DeactivateWidget();
			}
			);
		}
	}
}

UWidget* UConfirmScreen::NativeGetDesiredFocusTarget() const
{
	if (Buttons->GetNumEntries() != 0)
	{
		Buttons->GetAllEntries().Last()->SetFocus();
	}
	return Super::NativeGetDesiredFocusTarget();
}

void UConfirmScreen::NativeOnDeactivated()
{
	Super::NativeOnDeactivated();
	if (!bHasMadeChoice && CachedResultCallback)
	{
		CachedResultCallback(EConfirmButtonType::ECBT_Cancelled);
	}
	CachedResultCallback = nullptr;
}
