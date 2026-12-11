#pragma once

#include "CoreMinimal.h"
#include "RobotType.generated.h"

UENUM(BlueprintType)
enum class ERobotType : uint8
{
	ABB_IRB_1090 = 0,
	UR7e_920 = 1
};