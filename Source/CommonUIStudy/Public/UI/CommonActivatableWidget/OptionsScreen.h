// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/CommonActivatableWidget/ActivatableWidgetBase.h"
#include "OptionsScreen.generated.h"

class UOptionsDataRegistry;
class UFrontendTabListWidgetBase;
class UFrontendListView;
/**
 * 
 */
UCLASS(Abstract, BlueprintType, meta = (DisableNativeTick))
class COMMONUISTUDY_API UOptionsScreen : public UActivatableWidgetBase
{
	GENERATED_BODY()
protected:
	virtual void NativeOnActivated()override;
	virtual void NativeOnInitialized()override;
	virtual void NativeOnDeactivated()override;
	UFUNCTION(BlueprintCallable)
	void OnResetBoundActionTriggered();
	UFUNCTION(BlueprintCallable)
	void OnBackBoundActionTriggered();
	UFUNCTION()
	void OnOptionsTabSelected(FName TabId);
	UFUNCTION()
	void OnItemIsHoveredChanged(UObject* InItem,bool IsHover);
	UFUNCTION()
	void OnItemSelectionChanged(UObject* InItem);
private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UFrontendTabListWidgetBase>OptionsTabs;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UFrontendListView>CommonListView;
	UPROPERTY(Transient)
	TObjectPtr<UOptionsDataRegistry>CreatedOptionsDataRegistry;
	UPROPERTY(EditDefaultsOnly, Category = "FrontendAction", meta = (RowType = "/Script/CommonUI.CommonInputActionDataBase"))
	FDataTableRowHandle ResetAction;
	UOptionsDataRegistry* GetOrCreatOptionsDataRegistry();
};
