// Fill out your copyright notice in the Description page of Project Settings.


#include "AsyncActions/PushConfirmScreenAsync.h"
#include "Core/FrontendUISubsystem.h"

UPushConfirmScreenAsync* UPushConfirmScreenAsync::PushConfirmScreenAsync(const UObject* WorldContextObject, EConfirmScreenType ConfirmScreenType, FText ConfirmScreenTitle, FText ConfirmScreenMessage)
{
	if (!IsValid(GEngine))return nullptr;
	if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::LogAndReturnNull))
	{
		UPushConfirmScreenAsync* Node = NewObject<UPushConfirmScreenAsync>();
		if (IsValid(Node))
		{
			Node->CacheWeakWorld = World;
			Node->CacheConfirmScreenType = ConfirmScreenType;
			Node->CacheConfirmScreenTitle = ConfirmScreenTitle;
			Node->CacheConfirmScreenMessage = ConfirmScreenMessage;
			Node->RegisterWithGameInstance(World);
		}
		return Node;
	}
	return nullptr;
}

void UPushConfirmScreenAsync::Activate()
{
	UFrontendUISubsystem* FrontendUISubsystem = UFrontendUISubsystem::Get(CacheWeakWorld.Get());
	if (!IsValid(FrontendUISubsystem))return;
	FrontendUISubsystem->PushConfirmScreenToModalStackAsync(
		CacheConfirmScreenType,
		CacheConfirmScreenTitle,
		CacheConfirmScreenMessage,
		[this](EConfirmButtonType ClickedConfirmButtonType)
	{
		OnConfirmScreenButtonClicked.Broadcast(ClickedConfirmButtonType);
		SetReadyToDestroy();
	}
	);
}
