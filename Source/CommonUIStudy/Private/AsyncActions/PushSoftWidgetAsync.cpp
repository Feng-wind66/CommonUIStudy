// Fill out your copyright notice in the Description page of Project Settings.


#include "AsyncActions/PushSoftWidgetAsync.h"
#include "UI/CommonActivatableWidget/ActivatableWidgetBase.h"
#include "Core/FrontendUISubsystem.h"

UPushSoftWidgetAsync* UPushSoftWidgetAsync::PushSoftWidgetAsync(const UObject* WorldContextObject, APlayerController* OwningPlayerController, TSoftClassPtr<UActivatableWidgetBase> InSoftWidgetClass, FGameplayTag InWidgetStackTag, bool bFocusOnNewlyPushedWidget)
{
	check(!InSoftWidgetClass.IsNull());
	if (!IsValid(GEngine))return nullptr;
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UPushSoftWidgetAsync* Node = NewObject<UPushSoftWidgetAsync>();
		if (IsValid(Node))
		{
			Node->CachedWeakOwningWorld = World;
			Node->CachedWeakOwningPC = OwningPlayerController;
			Node->CachedSoftWidgetClass = InSoftWidgetClass;
			Node->CachedWidgetStackTag = InWidgetStackTag;
			Node->bCachedFocusOnNewlyPushedWidget = bFocusOnNewlyPushedWidget;
			Node->RegisterWithGameInstance(World);
		}
		
		return Node;
	}
	return nullptr;
}

void UPushSoftWidgetAsync::Activate()
{
	Super::Activate();
	UFrontendUISubsystem* FrontendUISubsystem = UFrontendUISubsystem::Get(CachedWeakOwningWorld.Get());//子系统中判断过了
	FrontendUISubsystem->PushSoftWidgetToStackAsync(
		CachedWidgetStackTag,
		CachedSoftWidgetClass,
		[this](EAsyncPushWidgetState AsyncPushWidgetState, UActivatableWidgetBase* PushedWidget)
	{
		if (!IsValid(PushedWidget))return;
		switch (AsyncPushWidgetState)
		{
		case EAsyncPushWidgetState::EAPWS_OnCreatedBeforePush:
		{
			PushedWidget->SetOwningPlayer(CachedWeakOwningPC.Get());
			OnWidgetCreatedBeforePush.Broadcast(PushedWidget);
		}
			break;
		case EAsyncPushWidgetState::EAPWS_AfterPush:
		{
			if (bCachedFocusOnNewlyPushedWidget)
			{
				if (UWidget* WidgetToFocus = PushedWidget->GetDesiredFocusTarget())
				{
					WidgetToFocus->SetFocus();
				}
			}
			OnWidgetPushedToStack.Broadcast(PushedWidget);
			SetReadyToDestroy();
		}
			break;
		default:
			break;
		}
	}
	);
}
