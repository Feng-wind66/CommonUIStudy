// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonListView.h"
#include "FrontendListView.generated.h"

class UListEntryMapping;
/**
 * 
 */
UCLASS()
class COMMONUISTUDY_API UFrontendListView : public UCommonListView
{
	GENERATED_BODY()
protected:
	virtual UUserWidget& OnGenerateEntryWidgetInternal(UObject* Item, TSubclassOf<UUserWidget> DesiredEntryClass, const TSharedRef<STableViewBase>& OwnerTable) override;
private:
#if WITH_EDITOR	
	virtual void ValidateCompiledDefaults(class IWidgetCompilerLog& CompileLog) const override;
#endif
	UPROPERTY(EditAnywhere)
	TObjectPtr<UListEntryMapping>ListEntryAsset;
};
