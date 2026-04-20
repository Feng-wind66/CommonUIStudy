// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Data/RegistryData/OptionsDataRegistry.h"
#include "UI/Data/ListData/ListDataObjectCollection.h"
#include "DeveloperSettings/FrontendGameUserSettings.h"
#include "UI/Helper/OptionsDataInteractionHelper.h"
#include "UI/Data/ListData/ListDataObjectString.h"

#define MAKE_OPTION_DATA_CONTROL(GetOrSetterFuncName)\
MakeShared<FOptionsDataInteractionHelper>(GET_FUNCTION_NAME_STRING_CHECKED(UFrontendGameUserSettings,GetOrSetterFuncName))
void UOptionsDataRegistry::InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer)
{
	InitGameplayCollectionTab();
	InitAudioCollectionTab();
	InitVideoCollectionTab();
	InitControlCollectionTab(InOwningLocalPlayer);
}

TArray<UListDataObjectBase*> UOptionsDataRegistry::GetListSorceItemBySelectedTabID(const FName& InSelectedTabID) const
{
	auto FoundCollectionPtr = RegisteredOptionsTabCollections.FindByPredicate(
		[InSelectedTabID](UListDataObjectCollection* TabCollection)->bool
	{
		return TabCollection->GetDataID() == InSelectedTabID;
	}
	);
	checkf(FoundCollectionPtr, TEXT("can not find this tab id: %s"), *InSelectedTabID.ToString());
	TArray<UListDataObjectBase*>ResultAllChildListData;
	(*FoundCollectionPtr)->GetAllChildListData(ResultAllChildListData);
	return ResultAllChildListData;
}

void UOptionsDataRegistry::InitGameplayCollectionTab()
{
	UListDataObjectCollection* GameplayCollectionTab = NewObject<UListDataObjectCollection>();
	GameplayCollectionTab->SetDataID(FName("GameplayCollectionTab"));
	GameplayCollectionTab->SetDataDisplayName(NSLOCTEXT("Options", "GameplayCollectionTab", "Gameplay"));
	{
		UListDataObjectString* GameDiffculty = NewObject<UListDataObjectString>();
		GameDiffculty->SetDataID(FName("GameDiffculty"));
		GameDiffculty->SetDataDisplayName(NSLOCTEXT("Options", "GameDiffculty", "GameDiffculty"));
		GameDiffculty->AddDynamicOptions(TEXT("Easy"), NSLOCTEXT("Options", "Easy", "Easy"));
		GameDiffculty->AddDynamicOptions(TEXT("Normal"), NSLOCTEXT("Options", "Normal", "Normal"));
		GameDiffculty->AddDynamicOptions(TEXT("Hard"), NSLOCTEXT("Options", "Hard", "Hard"));
		GameDiffculty->AddDynamicOptions(TEXT("VeryHard"), NSLOCTEXT("Options", "VeryHard", "VeryHard"));
		GameDiffculty->SetDynamicGetter(MAKE_OPTION_DATA_CONTROL(GetGameDifficulty));
		GameDiffculty->SetDynamicSetter(MAKE_OPTION_DATA_CONTROL(SetGameDifficulty));
		GameDiffculty->SetShouldApplySettingImmediately(true);
		GameplayCollectionTab->AddChildListData(GameDiffculty);
	}
	RegisteredOptionsTabCollections.Add(GameplayCollectionTab);
}

void UOptionsDataRegistry::InitAudioCollectionTab()
{
	UListDataObjectCollection* AudioCollectionTab = NewObject<UListDataObjectCollection>();
	AudioCollectionTab->SetDataID(FName("AudioCollectionTab"));
	AudioCollectionTab->SetDataDisplayName(NSLOCTEXT("Options", "AudioCollectionTab", "Audio"));
	RegisteredOptionsTabCollections.Add(AudioCollectionTab);
}

void UOptionsDataRegistry::InitVideoCollectionTab()
{
	UListDataObjectCollection* VideoCollectionTab = NewObject<UListDataObjectCollection>();
	VideoCollectionTab->SetDataID(FName("VideoCollectionTab"));
	VideoCollectionTab->SetDataDisplayName(NSLOCTEXT("Options", "VideoCollectionTab", "Video"));
	RegisteredOptionsTabCollections.Add(VideoCollectionTab);
}

void UOptionsDataRegistry::InitControlCollectionTab(ULocalPlayer* InOwningLocalPlayer)
{
	UListDataObjectCollection* ControlCollectionTab = NewObject<UListDataObjectCollection>();
	ControlCollectionTab->SetDataID(FName("ControlCollectionTab"));
	ControlCollectionTab->SetDataDisplayName(NSLOCTEXT("Options", "ControlCollectionTab", "Control"));
	RegisteredOptionsTabCollections.Add(ControlCollectionTab);
}
