// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/Data/ListData/ListDataObjectValue.h"
#include "ListDataObjectString.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FStringOptionEntry
{
	GENERATED_BODY()
public:
	FStringOptionEntry() = default;
	FStringOptionEntry(FString InString, FText InText) :InternalStringValue(InString), DisplayText(InText) {}
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString InternalStringValue;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText DisplayText;
};
UCLASS()
class COMMONUISTUDY_API UListDataObjectString : public UListDataObjectValue
{
	GENERATED_BODY()
public:
	void AddDynamicOptions(const FString& InString, const FText& InText);
	void AdvanceToNextOption();
	void BackToPreviousOption();
	const TArray<FText>& GetOptionsTextArray() { return TextOptionsArray; };
	FText GetCurrentOptionText() { return OptionsArray.IsValidIndex(CurrentOptionIndex)?OptionsArray[CurrentOptionIndex].DisplayText:FText();}
protected:
	virtual void OnDataObjectInitialized()override;
	UPROPERTY(BlueprintReadWrite)
	TArray<FStringOptionEntry>OptionsArray;
	UPROPERTY(BlueprintReadWrite)
	int32 CurrentOptionIndex = 0;
	UPROPERTY(BlueprintReadWrite)
	TArray<FText>TextOptionsArray;
};
