#pragma once
#include "CoreMinimal.h"
#include "FrontendEnums.generated.h"
UENUM(BlueprintType)
enum class EConfirmScreenType : uint8
{
    ECST_OK UMETA(DisplayName = "OK"),
    ECST_YesNo UMETA(DisplayName = "YesNo"),
    ECST_OkCancel UMETA(DisplayName = "OkCancel"),
    ECST_Unknown UMETA(Hidden)
};
UENUM(BlueprintType)
enum class EConfirmButtonType : uint8
{
    ECBT_Confirmed UMETA(DisplayName="Confirmed"),
    ECBT_Cancelled UMETA(DisplayName = "Cancelled"),
    ECBT_Closed UMETA(DisplayName = "Closed"),
    ECBT_Unknown UMETA(Hidden)
};
UENUM(BlueprintType)
enum class EOptionsListDataModifyType : uint8
{
    EOLDMT_DrectlyModified UMETA(DisplayName = "DrectlyModified"),
    EOLDMT_DependencyModified UMETA(DisplayName = "DependencyModified"),
    EOLDMT_ResetToDefault UMETA(DisplayName = "ResetToDefault"),
    EOLDMT_Unknown UMETA(Hidden)
};