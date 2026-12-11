#pragma once

#include "CoreMinimal.h"
#include "RobotArm_DT.h"
#include "GameFramework/GameModeBase.h"
#include "VirtualLab_GameModeBase.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRobotInstanceSignature, ARobotArm_DT*, robot);

UCLASS()
class COMODO_VIRTUAL_LAB_API AVirtualLab_GameModeBase : public AGameModeBase {
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ARobotArm_DT* Robot;
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FOnRobotInstanceSignature OnRobotInstance;
};
