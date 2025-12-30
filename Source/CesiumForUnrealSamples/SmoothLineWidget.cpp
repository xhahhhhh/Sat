// Copyright 2020-2021 CesiumGS, Inc. and Contributors


#include "SmoothLineWidget.h"
#include "Components/CanvasPanelSlot.h"
#include "Fonts/FontMeasure.h"

int32 USmoothLineWidget::NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	LayerId = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);

	if (bDrawCoordinateSystem)
	{
		DrawCoordinateSystem(OutDrawElements, LayerId, AllottedGeometry);
		LayerId++;
	}

	if (bEnableFill && MultiplyPoints.Num() >= 2)
	{
		DrawFillArea(OutDrawElements, LayerId, AllottedGeometry, MultiplyPoints, LineColor);
		LayerId++;
	}

	DrawSmoothLine(OutDrawElements, LayerId, AllottedGeometry, MultiplyPoints, ThickNess, LineColor);

	return LayerId + 1;
}

void USmoothLineWidget::SetValues(TArray<float> InValues)
{
	if (InValues.Num() < 2)return;

	MultiplyPoints.Empty();

	UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(this->Slot);
	if (CanvasPanelSlot == nullptr)return;

	float WidgetWidth = CanvasPanelSlot->GetSize().X;
	float WidgetHeight = CanvasPanelSlot->GetSize().Y;

	float Space = WidgetWidth / (InValues.Num() - 1);
	for (int32 Index = 0; Index < InValues.Num(); Index++)
	{
		FVector2D KeyPosition(Space * Index, WidgetHeight * (InValues[Index] / YMaxValue));
		MultiplyPoints.Add(KeyPosition);
	}

}

void USmoothLineWidget::DrawSmoothLine(FSlateWindowElementList& OutDrawElement, int LayerId, const FGeometry& InAllottedGeometry, TArray<FVector2D> InPoints, float InThickness, FColor InColor) const
{
	if (InPoints.Num() < 2)return;

	FRichCurve* RichCurve = new FRichCurve();

	for (FVector2D InPoint : InPoints)
	{
		FKeyHandle KeyHandle = RichCurve->AddKey(InPoint.X, InPoint.Y);
		RichCurve->SetKeyInterpMode(KeyHandle, CurveMode);
	}

	UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(this->Slot);
	if (CanvasPanelSlot == nullptr)return;

	TArray<FVector2D> ResultPoints;

	int32 Begin = 0;
	int32 End = (int32)(CanvasPanelSlot->GetSize().X);
	for (int32 X = Begin; X < End; X++)
	{
		float Y = RichCurve->Eval(X);
		FVector2D ResultPoint(X, Y);
		ResultPoints.Add(ResultPoint);
	}

	delete RichCurve;

	FSlateDrawElement::MakeLines(OutDrawElement,
		LayerId,
		InAllottedGeometry.ToPaintGeometry(),
		ResultPoints,
		ESlateDrawEffect::None,
		InColor,
		true,
		InThickness
	);
}

void USmoothLineWidget::DrawCoordinateSystem(FSlateWindowElementList& OutDrawElements, int32 LayerId, const FGeometry& InAllottedGeomotry) const
{
	UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(this->Slot);
	if (CanvasPanelSlot == nullptr) return;

	float WidgetWidth = CanvasPanelSlot->GetSize().X;
	float WidgetHeight = CanvasPanelSlot->GetSize().Y;

	TArray<FVector2D> XAxisPoints;
	XAxisPoints.Add(FVector2D(0, WidgetHeight));
	XAxisPoints.Add(FVector2D(WidgetWidth, WidgetHeight));

	TArray<FVector2D> YAxisPoints;
	YAxisPoints.Add(FVector2D(0, 0));
	YAxisPoints.Add(FVector2D(0, WidgetHeight));

	FSlateDrawElement::MakeLines(OutDrawElements,
		LayerId,
		InAllottedGeomotry.ToPaintGeometry(),
		XAxisPoints,
		ESlateDrawEffect::None,
		CoordinateColor,
		true,
		AxisThickness);

	FSlateDrawElement::MakeLines(OutDrawElements,
		LayerId,
		InAllottedGeomotry.ToPaintGeometry(),
		YAxisPoints,
		ESlateDrawEffect::None,
		CoordinateColor,
		true,
		AxisThickness);

	if (CoordinateXCount > 0)
	{
		float XSpacing = WidgetWidth / CoordinateXCount;
		for (int32 i = 0; i <= CoordinateXCount; i++)
		{
			float XPos = i * XSpacing;

			TArray<FVector2D> XPoints;
			XPoints.Add(FVector2D(XPos, WidgetHeight));
			XPoints.Add(FVector2D(XPos, WidgetHeight - 12));

			FSlateDrawElement::MakeLines(OutDrawElements,
				LayerId,
				InAllottedGeomotry.ToPaintGeometry(),
				XPoints,
				ESlateDrawEffect::None,
				CoordinateColor,
				true,
				AxisThickness);

			int32 CoordValue = XMaxValue - (XMaxValue - i * (XMaxValue / CoordinateXCount));
			FString Label = FString::Printf(TEXT("%d"), CoordValue);
			FVector2D LabelPosition(XPos - 5, WidgetHeight + 2);

			FSlateDrawElement::MakeText(OutDrawElements,
				LayerId,
				InAllottedGeomotry.ToPaintGeometry(LabelPosition, FVector2D(20, 10)),
				Label,
				LabelFont,
				ESlateDrawEffect::None,
				LabelColor);
		}
	}

	if (CoordinateYCount > 0)
	{
		float YSpacing = WidgetHeight / CoordinateYCount;
		for (int32 i = 0; i <= CoordinateYCount; i++)
		{
			float YPos = i * YSpacing;
			TArray<FVector2D> YPoints;
			YPoints.Add(FVector2D(0, WidgetHeight - YPos));
			YPoints.Add(FVector2D(12, WidgetHeight - YPos));

			FSlateDrawElement::MakeLines(OutDrawElements,
				LayerId,
				InAllottedGeomotry.ToPaintGeometry(),
				YPoints,
				ESlateDrawEffect::None,
				CoordinateColor,
				true,
				AxisThickness);

			int32 CoordValue = YMaxValue - (YMaxValue - i * (YMaxValue / CoordinateXCount));
			FString Label = FString::Printf(TEXT("%d"), CoordValue);
			FVector2D LabelPosition(-70, WidgetHeight - YPos);

			FSlateDrawElement::MakeText(OutDrawElements,
				LayerId,
				InAllottedGeomotry.ToPaintGeometry(LabelPosition, FVector2D(20, 10)),
				Label,
				LabelFont,
				ESlateDrawEffect::None,
				LabelColor);
		}
	}
	FSlateDrawElement::MakeText(OutDrawElements,
		LayerId,
		InAllottedGeomotry.ToPaintGeometry(FVector2D(WidgetWidth + 25, WidgetHeight + 30), FVector2D(30, 20)),
		XName,
		LabelFont,
		ESlateDrawEffect::None,
		LabelColor);

	FSlateDrawElement::MakeText(OutDrawElements,
		LayerId,
		InAllottedGeomotry.ToPaintGeometry(FVector2D(-40, -40), FVector2D(30, 20)),
		YName,
		LabelFont,
		ESlateDrawEffect::None,
		LabelColor);
}

void USmoothLineWidget::DrawFillArea(FSlateWindowElementList& OutDrawElements, int32 LayerId, const FGeometry& InAllottedGeomotry, const TArray<FVector2D>& InPoints, FColor InColor) const
{
	if (InPoints.Num() < 2)return;

	UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(this->Slot);
	if (CanvasPanelSlot == nullptr) return;

	float WidgetHeight = CanvasPanelSlot->GetSize().Y;

	FLinearColor FillColor = FLinearColor(InColor);
	FillColor.A = FillOpacity;

	FSlateBrush FillBrush;
	FillBrush.TintColor = FillColor;
	FillBrush.DrawAs = ESlateBrushDrawType::Image;

	for (int32 i = 0; i < InPoints.Num() - 1; i++)
	{
		FVector2D StartPoint = InPoints[i];
		FVector2D EndPoint = InPoints[i + 1];

		float Left = StartPoint.X;
		float Right = EndPoint.X;
		float Top = FMath::Min(StartPoint.Y, EndPoint.Y);
		float Bottom = WidgetHeight;

		if (Right > Left && Bottom > Top)
		{
			FVector2D Position(Left, Top);
			FVector2D Size(Right - Left, Bottom - Top);

			FSlateDrawElement::MakeBox(
				OutDrawElements,
				LayerId,
				InAllottedGeomotry.ToPaintGeometry(Position, Size),
				&FillBrush,
				ESlateDrawEffect::None,
				FillColor
			);
		}
	}

	//TArray<FSlateVertex> Vertices;
	//TArray<SlateIndex> Indices;

	/*for (int32 i = 0; i < InPoints.Num(); i++)
	{
		FVector2f Point = (FVector2f)InPoints[i];
		FSlateVertex Vertex;
		Vertex.Position = Point;
		Vertex.Color = InColor;
		Vertex.TexCoords[0] = Point.X;
		Vertex.TexCoords[1] = Point.Y;
		Vertices.Add(Vertex);
	}*/

	/*for (int32 i = InPoints.Num() - 1; i >= 0; i--)
	{
		FVector2D Point = InPoints[i];
		FSlateVertex Vertex;
		Vertex.Position = FVector2f(Point.X, WidgetHeight);
		Vertex.Color = FColor(FillColor.R, FillColor.G, FillColor.B, 0.0f);
		Vertex.TexCoords[0] = Point.X;
		Vertex.TexCoords[1] = WidgetHeight;
		Vertices.Add(Vertex);
	}*/

	/*int32 TotalVertices = InPoints.Num() * 2;
	for (int32 i = 0; i < InPoints.Num() - 1; i++)
	{
		Indices.Add(i);
		Indices.Add(i + 1);
		Indices.Add(InPoints.Num() + i);

		Indices.Add(i + 1);
		Indices.Add(InPoints.Num() + i + 1);
		Indices.Add(InPoints.Num() + i);
	}

	FSlateResourceHandle ResourceHandle = FSlateApplication::Get().GetRenderer()->GetResourceHandle(FillBrush);

	FSlateDrawElement::MakeCustomVerts(OutDrawElements,
		LayerId,
		ResourceHandle,
		Vertices,
		Indices,
		nullptr,
		0,
		0);*/
}
