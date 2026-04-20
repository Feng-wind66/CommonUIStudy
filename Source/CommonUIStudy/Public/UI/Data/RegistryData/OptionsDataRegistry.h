// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "OptionsDataRegistry.generated.h"
class UListDataObjectCollection;
class UListDataObjectBase;
/**
 * 
 */
UCLASS()
class COMMONUISTUDY_API UOptionsDataRegistry : public UObject
{
	GENERATED_BODY()
public:
	void InitOptionsDataRegistry(ULocalPlayer* InOwningLocalPlayer);
	const TArray<UListDataObjectCollection*>& GetRegisteredOptionsTabCollections()const { return RegisteredOptionsTabCollections; }
	TArray<UListDataObjectBase*>GetListSorceItemBySelectedTabID(const FName& InSelectedTabID)const;
private:
	void InitGameplayCollectionTab();
	void InitAudioCollectionTab();
	void InitVideoCollectionTab();
	void InitControlCollectionTab(ULocalPlayer* InOwningLocalPlayer);
	UPROPERTY(Transient)
	TArray<TObjectPtr<UListDataObjectCollection>> RegisteredOptionsTabCollections;
};
