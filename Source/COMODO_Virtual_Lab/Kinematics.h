#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Kinematics.generated.h"

UENUM(BlueprintType)
enum class ECorrectionType: uint8 {
	Equal,
	Negate,
	Quarter,
	NegQuarter
};

USTRUCT(BlueprintType)
struct F6AxesRobotParams {
	GENERATED_BODY()
	
	//angulos actuales del robot real
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="COMODO|Kinematics")
	TArray<double> theta;
	//el angulo de un eje con el siguiente
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="COMODO|Kinematics")
	TArray<double> alpha;
	//distancias de las barras
	//paralelo al eje de rotaci�n 
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="COMODO|Kinematics")
	TArray<double> d;
	//perpendicular al eje de rotaci�n 
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="COMODO|Kinematics")
	TArray<double> a;
	//angulos a los que llega el robot en cada eje
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="COMODO|Kinematics")
	TArray<double> AxisMin;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="COMODO|Kinematics")
	TArray<double> AxisMax;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "COMODO|Kinematics")
	TArray<ECorrectionType> ThetaCorrections;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "COMODO|Kinematics")
	TArray<ECorrectionType> ThetaCorrectionsUnreal;
	
	F6AxesRobotParams() {
		theta.Init(0.f,6);
		alpha = {0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
		d = {0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
		a = {0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
		AxisMin = {0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
		AxisMax = {0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
		ThetaCorrections.Init(ECorrectionType::Equal, 6);
		ThetaCorrectionsUnreal.Init(ECorrectionType::Equal, 6);
	}
	
	F6AxesRobotParams( const TArray<double>& InTheta, const TArray<double>& InAlpha, const TArray<double>& InD,
		const TArray<double>& InA, const TArray<double>& InMin, const TArray<double>& InMax,
		const TArray<ECorrectionType>& InCorrections, const TArray<ECorrectionType>& InCorrectionsUnreal){
		theta = InTheta;
		theta.SetNumZeroed(6);
		alpha = InAlpha;
		alpha.SetNumZeroed(6);
		d = InD;
		d.SetNumZeroed(6);
		a = InA;
		a.SetNumZeroed(6);
		AxisMin = InMin;
		AxisMax.SetNumZeroed(6);
		AxisMax = InMax;
		AxisMax.SetNumZeroed(6);
		ThetaCorrections = InCorrections;
		ThetaCorrectionsUnreal = InCorrectionsUnreal;
	}
};

UCLASS()
class COMODO_VIRTUAL_LAB_API UKinematics : public UBlueprintFunctionLibrary {
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "COMODO|Kinematics")
	static FMatrix GetTransformMatrix(double theta, double alpha, double d, double a);
	
	UFUNCTION(BlueprintCallable, Category = "COMODO|Kinematics")
	static FMatrix GetTransformMatrixAtPosition(F6AxesRobotParams RobotParams, TArray<double> JointAngles);
	
	UFUNCTION(BlueprintCallable, Category = "COMODO|Kinematics")
	static FMatrix GetRotationMatrix(const FRotator& Rotation);
	
	UFUNCTION(BlueprintCallable, Category = "COMODO|Kinematics")
	static FMatrix ChangeLocationInTransformMatrix(FMatrix TransformMatrix,const FVector& Location);
	
	UFUNCTION(BlueprintCallable, Category = "COMODO|Kinematics")
	static FVector GetLocationFromTransformMatrix(const FMatrix& TransformMatrix);
	
	UFUNCTION(BlueprintCallable, Category = "COMODO|Kinematics")
	static bool GetClosestIKAnglesToLocation(F6AxesRobotParams RobotParams, FMatrix TargetPosTransformMatrix, const TArray<double>& CurrentAxes,
		TArray<double>& OutAxes);
	
	static double GetCorrectedTheta(double Theta, ECorrectionType CorrectionType);
	
	UFUNCTION(BlueprintPure, Category = "COMODO|Kinematics")
	static TArray<double> GetCorrectedThetas(const TArray<double>& Thetas, const TArray<ECorrectionType>& Corrections);
	
private:
	// static double CalcTheta31(double K1, double K2, double K3);
	// static double CalcTheta32(double K1, double K2, double K3);
	static double CalcTheta2(double K1, double K2, double K3, double K4);
	//calcula matriz de roatcion de 3 respecto de 0
	static FMatrix CalcR30(double Theta1, double Theta2, double Theta3);
	static double CalcTheta4(const FMatrix& R);
	static double CalcTheta5(const FMatrix& R, double Theta4);
	static double CalcTheta6(const FMatrix& R, double Theta4);
	static bool IsAngleInValidRange(double Angle, double MinAngle, double MaxAngle);
	static TArray<double> SelectOptimalSolution(TArray<TArray<double>> Solutions, TArray<double> CurrentThetas);
};
