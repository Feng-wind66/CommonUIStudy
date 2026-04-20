// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "FrontendGameUserSettings.generated.h"

/**
 * 
 */
UCLASS()
class COMMONUISTUDY_API UFrontendGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()
public:
	static UFrontendGameUserSettings* GetUserSettings();
	UFUNCTION()
	FString GetGameDifficulty() const { return GameDiffculty; }
	UFUNCTION()
	void SetGameDifficulty(const FString& Difficulty) { GameDiffculty = Difficulty; }
private:
	UPROPERTY(Config)
	FString GameDiffculty;
};
