// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonTabList/FrontendTabListWidgetBase.h"
#include "UI/CommonButton/FrontendCommonButtonBase.h"
#include "Editor/WidgetCompilerLog.h"

void UFrontendTabListWidgetBase::RequestRegisterTab(const FName& InTabID, const FText& InTabDisplayName)
{
	RegisterTab(InTabID, TabButtonEntryWidgetClass, nullptr);
	if (UFrontendCommonButtonBase* FindButton = Cast<UFrontendCommonButtonBase>(GetTabButtonBaseByID(InTabID)))
	{
		FindButton->SetButtonText(InTabDisplayName);
	}
}
#if WITH_EDITOR	
void UFrontendTabListWidgetBase::ValidateCompiledDefaults(IWidgetCompilerLog& CompileLog) const
{
	Super::ValidateCompiledDefaults(CompileLog);
	if (!TabButtonEntryWidgetClass)
	{
		CompileLog.Error(FText::FromString(GetClass()->GetName() + " TabButtonEntryWidgetClass is not valid"));
	}
}
#endif