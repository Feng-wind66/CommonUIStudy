// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Data/ListData/ListDataObjectBase.h"
#include "ListDataObjectCollection.generated.h"

/**
 * 
 */
UCLASS()
class COMMONUISTUDY_API UListDataObjectCollection : public UListDataObjectBase
{
	GENERATED_BODY()
public:
	void AddChildListData(UListDataObjectBase*InChlidListData);
	virtual void GetAllChildListData(TArray<UListDataObjectBase*>& OutChildData) const override;
	virtual bool HasAnyChildListData() const override;
private:
	TArray<TObjectPtr<UListDataObjectBase>>ChildListDataArray;
};
