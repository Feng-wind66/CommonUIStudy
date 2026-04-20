// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/CommonButton/FrontendCommonRotator.h"
#include "CommonTextBlock.h"

void UFrontendCommonRotator::SetSlectedOptionByText(const FText& InText)
{
	const int32 Index = TextLabels.IndexOfByPredicate(
		[InText](const FText& Text)->bool
	{
		return Text.EqualTo(InText);
	}
	);
	if (Index != INDEX_NONE)
	{
		SetSelectedItem(Index);
	}
	else
	{
		MyText->SetText(InText);
	}
}
