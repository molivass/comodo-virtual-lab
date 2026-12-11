#include "TranslationGizmoComponent.h"
#include "VirtualLab_GameModeBase.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kinematics.h"

void UTranslationGizmoComponent::Dragged(const FVector2D MouseDelta) {
	const AVirtualLab_GameModeBase* GameMode = Cast<AVirtualLab_GameModeBase>(GetWorld()->GetAuthGameMode());
	if (!GameMode) return;

	const APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if(!PlayerController) return;
	
	const FRotator CameraRotation = PlayerController->PlayerCameraManager->GetCameraRotation();
	const FVector CameraUp = UKismetMathLibrary::GetUpVector(CameraRotation);
	const FVector CameraRight = UKismetMathLibrary::GetRightVector(CameraRotation);
	
	const FVector AxisDirection = GetForwardVector();
	FVector2D ScreenAxisDirection;
    ScreenAxisDirection.X = FVector::DotProduct(AxisDirection,CameraRight);
    ScreenAxisDirection.Y = FVector::DotProduct(AxisDirection,CameraUp);
    ScreenAxisDirection.Normalize();
	
	const float MoveAmount = FVector2D::DotProduct(MouseDelta, ScreenAxisDirection);

	const FTransform ActorTransform = GameMode->Robot->GetActorTransform();
	FRotator LocalRot = ActorTransform.InverseTransformRotation(GameMode->Robot->Link6->GetComponentQuat()).Rotator();
	LocalRot = FRotator(LocalRot.Pitch, LocalRot.Yaw-180, LocalRot.Roll);
	// UE_LOG(LogTemp, Warning, TEXT("%f, %f, %f"), LocalRot.Pitch, LocalRot.Yaw-180, LocalRot.Roll);

	const FVector WorldLocation = GameMode->Robot->Link6->GetComponentLocation();
	const FVector NewWorldPos = WorldLocation + (AxisDirection * MoveAmount);
	FVector NewLocalPos = ActorTransform.InverseTransformPosition(NewWorldPos);
	NewLocalPos = FVector(-NewLocalPos.X, NewLocalPos.Y, NewLocalPos.Z);

	// UE_LOG(LogTemp, Display, TEXT("World:%f-%f-%f"), WorldLocation.X, WorldLocation.Y, WorldLocation.Z);
	// UE_LOG(LogTemp, Display, TEXT("NewWorld:%f-%f-%f"), NewWorldPos.X, NewWorldPos.Y, NewWorldPos.Z);
	// UE_LOG(LogTemp, Display, TEXT("NewWLocal:%f-%f-%f"), NewLocalPos.X, NewLocalPos.Y, NewLocalPos.Z);
	// const FMatrix RotationMatrix = UKinematics::GetRotationMatrix(LocalRot);
	//UE_LOG(LogTemp, Display, TEXT("%f,%f,%f,%f,%f,%f"), GameMode->Robot->GetCurrentThetas()[0], GameMode->Robot->GetCurrentThetas()[1], GameMode->Robot->GetCurrentThetas()[2], GameMode->Robot->GetCurrentThetas()[3], GameMode->Robot->GetCurrentThetas()[4], GameMode->Robot->GetCurrentThetas()[5] );
	
	TArray<double> CorrectedThetas = {0,0,0,0,0,0};
	for (int i = 0; i < GameMode->Robot->DesiredTheta.Num(); i++) {
		CorrectedThetas[i] = UKinematics::GetCorrectedTheta(GameMode->Robot->DesiredTheta[i], GameMode->Robot->RobotDhParams.ThetaCorrections[i]);
		// UE_LOG(LogTemp, Display, TEXT("%f-"), CorrectedThetas[i]);
	}
	
	const FMatrix RotationMatrix = UKinematics::GetTransformMatrixAtPosition(GameMode->Robot->RobotDhParams, CorrectedThetas);
	const FMatrix TransformMatrix = UKinematics::ChangeLocationInTransformMatrix(RotationMatrix, NewLocalPos);	
	// UE_LOG(LogTemp,Warning, TEXT("RotMatrix\n %f %f %f %f\n%f %f %f %f\n%f %f %f %f\n\n"), 
	// 	TransformMatrix.M[0][0],TransformMatrix.M[0][1],TransformMatrix.M[0][2],TransformMatrix.M[0][3],
	// 	TransformMatrix.M[1][0],TransformMatrix.M[1][1],TransformMatrix.M[1][2],TransformMatrix.M[1][3],
	// 	TransformMatrix.M[2][0],TransformMatrix.M[2][1],TransformMatrix.M[2][2],TransformMatrix.M[2][3]);
	
	
	TArray<double> NewJointAngles;
	UKinematics::GetClosestIKAnglesToLocation(GameMode->Robot->RobotDhParams, TransformMatrix, CorrectedThetas, NewJointAngles );
	if(NewJointAngles.Num() != 0) {
		GameMode->Robot->MoveJoints(NewJointAngles);
	}
}
