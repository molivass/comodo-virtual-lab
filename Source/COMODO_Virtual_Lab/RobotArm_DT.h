#pragma once

#include "CoreMinimal.h"
#include "GizmoComponent.h"
#include "Kinematics.h"
#include "GameFramework/Actor.h"
#include "RobotType.h"
#include "RobotArm_DT.generated.h"


UCLASS()
class COMODO_VIRTUAL_LAB_API ARobotArm_DT : public AActor {
	GENERATED_BODY()
	
public:	
	ARobotArm_DT();
	
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	ERobotType robotType;

public:

	virtual void Tick(float DeltaTime) override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "COMODO|Components")
	USceneComponent* Root;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* Base;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* Link1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* Link2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* Link3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* Link4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* Link5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* Link6;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* Tool;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	USceneComponent* TCP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UChildActorComponent* TransformGizmo;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* GhostBase;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* GhostLink1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* GhostLink2;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* GhostLink3;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* GhostLink4;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* GhostLink5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* GhostLink6;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Components")
	UStaticMeshComponent* GhostTool;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Kinematics")
	TArray<double> DesiredTheta = {0.f,0.f,0.f,0.f,0.f,0.f};
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Kinematics")
	F6AxesRobotParams RobotDhParams;

	UFUNCTION(BlueprintPure, Category = "COMODO|Kinematics")
	TArray<double> GetCurrentThetas() {return RobotDhParams.theta;}
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "COMODO|Robot")
	void MoveJoints(const TArray<double>& JointAngles);
	
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "COMODO|Robot")
	void HideGizmos();
	
	UFUNCTION(BlueprintCallable, Category = "COMODO|Robot")
	void SetLinkRotation(USceneComponent* Link,double AxisValue);
	

private:
	TArray<UStaticMeshComponent*> links;
	
};
