// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/FrontendUISubsystem.h"
#include "Tags/MTags.h"
#include "FunctionLibrary/FrontendFunctionLibrary.h"
#include "UI/CommonWidget/PrimaryLayout.h"
#include "UI/CommonActivatableWidget/ConfirmScreen.h"
#include "Widgets/CommonActivatableWidgetContainer.h"
#include "Engine/AssetManager.h"
#include "UI/CommonActivatableWidget/ActivatableWidgetBase.h"
UFrontendUISubsystem* UFrontendUISubsystem::Get(const UObject* WorldContextObject)
{
	if (IsValid(GEngine))
	{
		UWorld*World=GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
		return UGameInstance::GetSubsystem<UFrontendUISubsystem>(World->GetGameInstance());
	}
	return nullptr;
}

bool UFrontendUISubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	if (CastChecked<UGameInstance>(Outer)->IsDedicatedServerInstance())return false;
	TArray<UClass*>FoundClasses;
	GetDerivedClasses(GetClass(), FoundClasses);
	return FoundClasses.IsEmpty();
}

void UFrontendUISubsystem::RegisterCreatedPrimaryLayoutWidget(UPrimaryLayout* InCreated)
{
	check(InCreated);
	CreatedPrimaryLayout = InCreated;
}

void UFrontendUISubsystem::PushSoftWidgetToStackAsync(const FGameplayTag& InWidgetStackTag, TSoftClassPtr<UActivatableWidgetBase> InSoftWidgetClass, TFunction<void(EAsyncPushWidgetState, UActivatableWidgetBase*)> AysncPushStateCallback)
{
	check(!InSoftWidgetClass.IsNull());
	UAssetManager::Get().GetStreamableManager().RequestAsyncLoad(
		InSoftWidgetClass.ToSoftObjectPath(),
		FStreamableDelegate::CreateLambda(
			[InSoftWidgetClass, this, InWidgetStackTag, AysncPushStateCallback]()
	{
		UClass* LoadedWidgetClass = InSoftWidgetClass.Get();
		check(CreatedPrimaryLayout && LoadedWidgetClass);
		UCommonActivatableWidgetContainerBase* FoundWidgetStack = CreatedPrimaryLayout->FindWidgetStackByTag(InWidgetStackTag);
		UActivatableWidgetBase* CreatedWidget=FoundWidgetStack->AddWidget<UActivatableWidgetBase>(
			LoadedWidgetClass,
			[AysncPushStateCallback](UActivatableWidgetBase&CreatedWidgetInstance)
		{
			AysncPushStateCallback(EAsyncPushWidgetState::EAPWS_OnCreatedBeforePush,&CreatedWidgetInstance);
		}
		);
		AysncPushStateCallback(EAsyncPushWidgetState::EAPWS_AfterPush,CreatedWidget);
	}
		)
	);
}

void UFrontendUISubsystem::PushConfirmScreenToModalStackAsync(EConfirmScreenType InScreenType, const FText& InScreenTitle, const FText& InScreenMsg, TFunction<void(EConfirmButtonType)> ButtonClickedCallback)
{
	PushSoftWidgetToStackAsync(
		MTags::Maple_UI_WidgetStack_Modal,
		UFrontendFunctionLibrary::GetWidgetSoftClassByTag(MTags::Maple_UI_Widget_ConfirmScreen),
		[InScreenType,InScreenTitle,InScreenMsg,ButtonClickedCallback](EAsyncPushWidgetState PushWidgetState, UActivatableWidgetBase* PushedWidget)
	{
		if (PushWidgetState == EAsyncPushWidgetState::EAPWS_OnCreatedBeforePush)
		{
			UConfirmScreenInfoObject* ScreenInfo = UConfirmScreenInfoObject::CreateConfirmScreenByEnum(InScreenTitle, InScreenMsg, InScreenType);
			UConfirmScreen* ConfirmScreen = CastChecked<UConfirmScreen>(PushedWidget);
			if (IsValid(ScreenInfo) &&IsValid(ConfirmScreen))
			{
				ConfirmScreen->InitConfirmScreen(ScreenInfo, ButtonClickedCallback);
			}
		}
	}
	);
}
