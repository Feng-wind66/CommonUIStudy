// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "ListEntryMapping.generated.h"

class UListDataObjectBase;
class UListEntryBase;
/**
 * 
 */
UCLASS()
class COMMONUISTUDY_API UListEntryMapping : public UDataAsset
{
	GENERATED_BODY()
public:
	TSubclassOf<UListEntryBase>FindEntryWidgetClassByDataObject(UListDataObjectBase*InDataObject)const;
private:
	UPROPERTY(EditDefaultsOnly)
	TMap<TSubclassOf<UListDataObjectBase>, TSubclassOf<UListEntryBase>>ListEntryMap;
};
