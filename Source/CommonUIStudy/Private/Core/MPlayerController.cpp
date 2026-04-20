

#include "Core/MPlayerController.h"
#include"Kismet/GameplayStatics.h"
#include"Camera/CameraActor.h"
void AMPlayerController::OnPossess(APawn* PossessPawn)
{
	Super::OnPossess(PossessPawn);
	TArray<AActor*>CameraArray;
	UGameplayStatics::GetAllActorsOfClassWithTag(this, ACameraActor::StaticClass(), FName(TEXT("MenuCamera")), CameraArray);
	if (!CameraArray.IsEmpty())
	{
		SetViewTarget(CameraArray[0]);//还有一个withblend的函数
	}
	/*
	蓝图中:
	创建了PrimaryLayout并添加到了Viewport
	调用FrontendUISubsystem的
	*/
}
