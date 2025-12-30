// Copyright 2020-2021 CesiumGS, Inc. and Contributors

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SmoothLineWidget.generated.h"

/**
 * 
 */
UCLASS()
class CESIUMFORUNREALSAMPLES_API USmoothLineWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual int32 NativePaint(const FPaintArgs& Args,
		const FGeometry& AllottedGeometry,
		const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements,
		int32 LayerId,
		const FWidgetStyle& InWidgetStyle,
		bool bParentEnabled) const override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Config")
	float ThickNess;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Config")
	FColor LineColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Curve Config")
	TEnumAsByte<ERichCurveInterpMode> CurveMode;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	bool bDrawCoordinateSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	FColor CoordinateColor = FColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	float AxisThickness = 1.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	float XMaxValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	float YMaxValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	FString XName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	FString YName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	float CoordinateCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	int32 CoordinateXCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	int32 CoordinateYCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	FSlateFontInfo LabelFont;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Coordinate System")
	FColor LabelColor = FColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fill ")
	bool bEnableFill;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fill ")
	float FillOpacity;

	UFUNCTION(BlueprintCallable)
	void SetValues(TArray<float> InValues);

private:
	TArray<FVector2D> MultiplyPoints;

	void DrawSmoothLine(FSlateWindowElementList& OutDrawElement,
		int LayerId,
		const FGeometry& InAllottedGeometry,
		TArray<FVector2D> InPoints,
		float InThickness,
		FColor InColor
		) const;

	void DrawCoordinateSystem(FSlateWindowElementList& OutDrawElements,
		int32 LayerId,
		const FGeometry& InAllottedGeomotry)const;

	void DrawFillArea(FSlateWindowElementList& OutDrawElements,
		int32 LayerId,
		const FGeometry& InAllottedGeomotry,
		const TArray<FVector2D>& InPoints,
		FColor InColor)const;
};
