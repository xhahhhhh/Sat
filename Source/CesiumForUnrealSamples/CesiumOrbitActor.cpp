#include "CesiumOrbitActor.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Engine/Canvas.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/TextureRenderTarget2D.h"
#include "CanvasItem.h"
#include "CanvasTypes.h"
#define GridLength 10000
#define HighLength 100000000

ACesiumOrbitActor::ACesiumOrbitActor()
{
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Root->SetupAttachment(RootComponent);

	MainMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MainMesh"));
	MainMesh->AttachToComponent(Root, FAttachmentTransformRules::KeepRelativeTransform);

	PrimaryActorTick.bCanEverTick = true;

	//PrimaryActorTick.bStartWithTickEnabled = false;

	//CurrentTime = 0.0f;
	//TotalOrbitTime = 0.0f;

	CPPTimeLineComponent = CreateDefaultSubobject<UTimelineComponent>(TEXT("CPPTimeLine"));

}

// Called when the game starts or when spawned
void ACesiumOrbitActor::BeginPlay()
{
	Super::BeginPlay();

	//初始化Timeline并绑定回调
	if (TimeLineCurve)
	{
		TimeLineProgress.BindDynamic(this,&ACesiumOrbitActor::HandleTimeLine);
		CPPTimeLineComponent->AddInterpFloat(TimeLineCurve, TimeLineProgress);

		TimelineFinished.BindDynamic(this, &ACesiumOrbitActor::TimeLineFinished);
		CPPTimeLineComponent->SetTimelineFinishedFunc(TimelineFinished);

		CPPTimeLineComponent->SetLooping(false);
		CPPTimeLineComponent->SetTimelineLength(60.f);

		//CPPTimeLineComponent->PlayFromStart();
	}



	//MStartPoint = FVector(0, 0, 100);
	//MEndPoint = FVector(10000000, 10000000, 100);
	//isCalc = false;
	//if (type)
	//{
	//    //GetPoint(MStartPoint, MEndPoint, GridLength , mVertex1, mRoadGrid1);

	//}

   /* GetPoint(MStartPoint, MEndPoint, GridLength, mVertex2, mRoadGrid2);
	GetPoint(MStartPoint, MEndPoint, GridLength, mVertex3, mRoadGrid3);
	GetPoint(MStartPoint, MEndPoint, GridLength, mVertex4, mRoadGrid4);*/
	//DrawHeatmap1(MStartPoint,MEndPoint, mRoadGrid1);
	//DrawHeatmap2(MStartPoint, MEndPoint, mRoadGrid1);
	//DrawHeatmap3(MStartPoint, MEndPoint, mRoadGrid1);
	//DrawHeatmap4(MStartPoint, MEndPoint, mRoadGrid1);

	//if (!OrbitDataTable)
	//{
	//    UE_LOG(LogTemp, Error, TEXT("OrbitDataTable is NULL! Make sure it is assigned in Blueprint or C++."));
	//}

	//InitializeOrbitData(); // 初始化轨道数据

	//if (OrbitData.Num() > 0)
	//{
	//    const auto& First = OrbitData[0];
	//    FVector StartLoc = FVector(First.x, First.y, First.z) * PositionScale;
	//    SetActorLocation(StartLoc);
	//}
}

// Called every frame
void ACesiumOrbitActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
//	CurrentTime += DeltaTime;
//	if (CurrentTime >= TotalOrbitTime)
//	{
//		CurrentTime = FMath::Fmod(CurrentTime, TotalOrbitTime);
//	}
//
//	CurrentAlpha = FMath::Clamp(CurrentTime/TotalOrbitTime, 0.f, 1.f);
//
//	if (GeoRefSystem && NextData.x != 0 && CurrentData.x != 0)
//	{
//		GeoRefSystem->GeographicToEngine(FGeographicCoordinates(CurrentData.x, CurrentData.y, CurrentData.z), CurrentEnginePoint);
//		GeoRefSystem->GeographicToEngine(FGeographicCoordinates(NextData.x, NextData.y, NextData.z), NextEnginePoint);
//
//
//		InterpPoint = GetInterpLoc(CurrentEnginePoint, NextEnginePoint, CurrentAlpha);
//		SetActorLocation(InterpPoint);
//
//	}

	//float Alpha = FMath::Min(CurrentTime / TotalOrbitTime, 1.f);

//if (NextData.x != CurrentData.x)
//{
//	projectedPoint = GetInterpLoc(60);
//	SetActorLocation(enginePoint);
//}

// 获取插值后的位置和速度
//FVector NewLocation = GetInterpolatedLocation(CurrentTime);
//FVector NewVelocity = GetInterpolatedVelocity(CurrentTime);
//projectedPoint = NewLocation;
//// 更新位置（可以根据速度调整位置）
//SetActorLocation(enginePoint);
//SetPoint(enginePoint, mRoadGrid1);

//void ACesiumOrbitActor::SetPoint(FVector MenginePoint, std::vector<std::vector<GridInfo>>& RoadGrid)
//{
//    float Elevation;
//    // 遍历 mRoadGrid 的每个格网
//    for (int row = 0; row < RoadGrid.size(); ++row)
//    {
//        for (int col = 0; col < RoadGrid[row].size(); ++col)
//        {
//            // 获取当前 GridInfo 对象
//            GridInfo& currentGrid = RoadGrid[row][col];
//
//            // 计算方向向量
//            FVector Direction = MenginePoint - currentGrid.Vertex;
//            Direction.Normalize();
//
//            // 计算仰角
//            float ElevationRadians = FMath::Asin(Direction.Z); // 弧度值
//            Elevation = FMath::RadiansToDegrees(ElevationRadians); // 角度值
//           
//
//        }
//    }
//
//}

//void ACesiumOrbitActor::InitializeOrbitData()
//{
//    OrbitData.Empty();
//    if (OrbitDataTable)
//    {
//        //UE_LOG(LogTemp, Log, TEXT("OrbitDataTable Valid"));
//        TArray<FOrbitData*> Rows;
//        OrbitDataTable->GetAllRows<FOrbitData>(TEXT("InitializeOrbitData"), Rows);
//        //UE_LOG(LogTemp, Log, TEXT("Rows Num: %d"), Rows.Num());
//        for (const FOrbitData* Row : Rows)
//        {
//            if (Row)
//            {
//               /* UE_LOG(LogTemp, Log, TEXT("Time: %f, X: %f, Y: %f, Z: %f, Vx: %f, Vy: %f, Vz: %f"),
//                    Row->time, Row->x, Row->y, Row->z, Row->Vx, Row->Vy, Row->Vz);*/
//                OrbitData.Add(*Row);
//            }
//            else
//            {
//                UE_LOG(LogTemp, Error, TEXT("Row is nullptr"));
//            }
//        }
//    }
//    else
//    {
//        UE_LOG(LogTemp, Error, TEXT("OrbitDataTable is nullptr"));
//    }
//
//
//    if (OrbitData.Num() > 0)
//    {
//        TotalOrbitTime = OrbitData.Last().time;
//        UE_LOG(LogTemp, Warning, TEXT("TotalOrbitTime: %f"), TotalOrbitTime);
//    }
//}

void ACesiumOrbitActor::GetPoint(FVector StartPoint, FVector EndPoint, int32 SamplePerMeter, std::vector<std::vector<FVector>>& Vertex, std::vector<std::vector<GridInfo>>& RoadGrid) {


	int32 StartX = StartPoint.X;
	int32 StartY = StartPoint.Y;
	int32 StartZ = StartPoint.Z;

	int32 EndX = EndPoint.X;
	int32 EndY = EndPoint.Y;
	int32 EndZ = EndPoint.Z;

	FVector CurrentPoint;

	int32 SamplesPerRow = abs((EndX - StartX) / SamplePerMeter);
	int32 SamplesPerColumn = abs((EndY - StartY) / SamplePerMeter);

	Vertex.resize(SamplesPerRow);
	RoadGrid.resize(SamplesPerRow);
	for (int i = 0; i < SamplesPerRow; ++i) {
		Vertex[i].resize(SamplesPerColumn);
		RoadGrid[i].resize(SamplesPerColumn);
	}
	int32 Row = 0, Col = 0;
	float i = 0, j = 0;

	int64 index = 0;
	FVector CenterPoint = { (float)(StartPoint.X + EndPoint.X) / 2 ,(float)(StartPoint.Y + EndPoint.Y) / 2,(float)((StartPoint.Z + EndPoint.Z) / 2.0) };
	UCanvas* Canvas1;
	FVector2D Size1;
	FDrawToRenderTargetContext Context1;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(GetWorld(), RenderTarget1, Canvas1, Size1, Context1);

	// 计算 BlockSize（每个格网的像素大小）b
	int32 PhysicalWidth = EndPoint.X - StartPoint.X;  // 物理宽度
	int32 PhysicalHeight = EndPoint.Y - StartPoint.Y; // 物理高度

	// 计算每个格网在渲染目标上的像素大小
	int32 BlockSizeX = Size1.X / (PhysicalWidth / GridLength); // 水平方向每个格网的像素大小
	int32 BlockSizeY = Size1.Y / (PhysicalHeight / GridLength); // 垂直方向每个格网的像素大小

	for (Row = 0, i = (int)StartPoint.X; i < (int)EndPoint.X; i += SamplePerMeter, Row++) {
		for (Col = 0, j = (int)StartPoint.Y; j < (int)EndPoint.Y; j += SamplePerMeter, Col++) {
			CurrentPoint = { (float)i ,(float)j,(float)((StartPoint.Z + EndPoint.Z) / 2.0) };
			FVector tmpDistVector = CurrentPoint - CenterPoint;
			float fDist = tmpDistVector.Size();
			float angle = FMath::Atan(fDist / HighLength) * 180.0f / PI;
			float gain = GetGain(angle);
			GridInfo MyGrid;
			MyGrid.Power = gain;
			// 获取当前 GridInfo 对象

			// 计算当前格网在渲染目标上的位置
			int32 PixelX = Row * BlockSizeX; // 列索引 * 分块大小
			int32 PixelY = Col * BlockSizeY; // 行索引 * 分块大小

			FLinearColor RandomColor;
			RandomColor.R = gain / 40;

			// 绘制当前格网
			Canvas1->K2_DrawBox(FVector2D(PixelX, PixelY), FVector2D(BlockSizeX, BlockSizeY), 1.0f, RandomColor);

			// 计算当前格网在渲染目标上的位置
			//int32 PixelX = Col; // 列索引 * 分块大小
			//int32 PixelY = Row; // 行索引 * 分块大小

			// 随机选择一种颜色
			/*int32 RandomIndex = FMath::RandRange(0, Colors.Num() - 1);*/
			/*FLinearColor RandomColor;

			RandomColor.R = gain/40;*/
			/*
			RandomColor.G = gain * 255 / 40;
			RandomColor.B = gain * 255 / 40;
			RandomColor.A = gain * 255 / 40;*/

			/*FCanvasPointItem PointItem(FVector2D(PixelX, PixelY), RandomColor);*/
			// 绘制当前格网
			/*Canvas1->DrawItem(PointItem);*/
			//Canvas1->K2_DrawBox(FVector2D(PixelX, PixelY), FVector2D(1, 1), 1.0f, RandomColor);
		   /* Vertex[Row][Col] = CurrentPoint;
			MyGrid.Id = index++;*/
			/*  MyGrid.Length = SamplePerMeter;
			  MyGrid.Width = SamplePerMeter;
			  MyGrid.Vertex = CurrentPoint;*/
			RoadGrid[Row][Col] = MyGrid;
		}
	}
	// 结束绘制
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(GetWorld(), Context1);
}
float ACesiumOrbitActor::GetGain(float angle)
{
	TArray<FAntennaData*> Rows;
	AntennaDataTable->GetAllRows<FAntennaData>(TEXT("InitializeOrbitData"), Rows);
	//UE_LOG(LogTemp, Log, TEXT("Rows Num: %d"), Rows.Num());
	for (const FAntennaData* Row : Rows)
	{
		if (Row->angle >= angle)
		{
			/* UE_LOG(LogTemp, Log, TEXT("Time: %f, X: %f, Y: %f, Z: %f, Vx: %f, Vy: %f, Vz: %f"),
				 Row->time, Row->x, Row->y, Row->z, Row->Vx, Row->Vy, Row->Vz);*/
				 /*OrbitData.Add(*Row);*/
			return Row->gain;
		}
		//else
		//{
		//    return 0;
		//    //UE_LOG(LogTemp, Error, TEXT("Row is nullptr"));
		//}
	}
	return 0;
}

//时间轴调用函数
void ACesiumOrbitActor::HandleTimeLine(float Value)
{
	GetInterpLoc(Value);
}
void ACesiumOrbitActor::TimeLineFinished()
{
}
void ACesiumOrbitActor::DrawHeatmap1(FVector StartPoint, FVector EndPoint, std::vector<std::vector<GridInfo>>& RoadGrid)
{
	if (!RenderTarget1)
	{
		UE_LOG(LogTemp, Warning, TEXT("Render Target is not set!"));
		return;
	}

	// 创建一个临时的 UCanvas 对象
	UCanvas* Canvas1;
	FVector2D Size1;
	FDrawToRenderTargetContext Context1;
	UKismetRenderingLibrary::BeginDrawCanvasToRenderTarget(GetWorld(), RenderTarget1, Canvas1, Size1, Context1);

	// 定义三种颜色
	TArray<FLinearColor> Colors = {
	   FLinearColor::Red,   // 红色
	   FLinearColor::Green, // 绿色
	   FLinearColor::Blue   // 蓝色
	};

	// 计算 BlockSize（每个格网的像素大小）b
	int32 PhysicalWidth = EndPoint.X - StartPoint.X;  // 物理宽度
	int32 PhysicalHeight = EndPoint.Y - StartPoint.Y; // 物理高度

	// 计算每个格网在渲染目标上的像素大小
	int32 BlockSizeX = Size1.X / (PhysicalWidth / GridLength); // 水平方向每个格网的像素大小
	int32 BlockSizeY = Size1.Y / (PhysicalHeight / GridLength); // 垂直方向每个格网的像素大小

	// 遍历 mRoadGrid 的每个格网
	for (int row = 0; row < RoadGrid.size(); ++row)
	{
		for (int col = 0; col < RoadGrid[row].size(); ++col)
		{
			// 获取当前 GridInfo 对象
			GridInfo& currentGrid = RoadGrid[row][col];

			// 计算当前格网在渲染目标上的位置
			int32 PixelX = col * BlockSizeX; // 列索引 * 分块大小
			int32 PixelY = row * BlockSizeY; // 行索引 * 分块大小

			// 随机选择一种颜色
			int32 RandomIndex = FMath::RandRange(0, Colors.Num() - 1);
			FLinearColor RandomColor;
			RandomColor.R = currentGrid.Power / 40;

			// 绘制当前格网
			Canvas1->K2_DrawBox(FVector2D(PixelX, PixelY), FVector2D(BlockSizeX, BlockSizeY), 1.0f, RandomColor);

			// 打印调试信息
		  /*  UE_LOG(LogTemp, Log, TEXT("Grid[%d][%d]: PixelX=%d, PixelY=%d, Color=(%f, %f, %f)"),
				row, col, PixelX, PixelY, RandomColor.R, RandomColor.G, RandomColor.B);*/
		}
	}

	// 结束绘制
	UKismetRenderingLibrary::EndDrawCanvasToRenderTarget(GetWorld(), Context1);
}

//FVector ACesiumOrbitActor::GetInterpolatedLocation(float InCurrentTime) const
//{
//	if (OrbitData.Num() < 2)
//	{
//		// UE_LOG(LogTemp, Warning, TEXT("OrbitData is not loaded or has insufficient points."));
//		return FVector::ZeroVector;
//	}
//
//	if (InCurrentTime < OrbitData[0].time)
//	{
//		return FVector(OrbitData[0].x, OrbitData[0].y, OrbitData[0].z) * PositionScale;
//	}
//	if (InCurrentTime > OrbitData.Last().time)
//	{
//		return FVector(OrbitData.Last().x, OrbitData.Last().y, OrbitData.Last().z) * PositionScale;
//	}
//
//	int32 Index = 0;
//	for (; Index < OrbitData.Num() - 1; Index++)
//	{
//		if (InCurrentTime >= OrbitData[Index].time && InCurrentTime <= OrbitData[Index + 1].time)
//		{
//			break;
//		}
//	}
//
//	const FOrbitData& Start = OrbitData[Index];
//	const FOrbitData& End = OrbitData[Index + 1];
//	float Alpha = (InCurrentTime - Start.time) / (End.time - Start.time);
//
//	float X = FMath::Lerp(Start.x, End.x, Alpha);
//	float Y = FMath::Lerp(Start.y, End.y, Alpha);
//	float Z = FMath::Lerp(Start.z, End.z, Alpha);
//
//	return FVector(X, Y, Z) * PositionScale;
//}
//
//FVector ACesiumOrbitActor::GetInterpolatedVelocity(float InCurrentTime) const
//{
//	if (OrbitData.Num() < 2)
//	{
//		//UE_LOG(LogTemp, Warning, TEXT("OrbitData is not loaded or has insufficient points."));
//		return FVector::ZeroVector;
//	}
//
//	if (InCurrentTime < OrbitData[0].time)
//	{
//		return FVector(OrbitData[0].Vx, OrbitData[0].Vy, OrbitData[0].Vz);
//	}
//	if (InCurrentTime > OrbitData.Last().time)
//	{
//		return FVector(OrbitData.Last().Vx, OrbitData.Last().Vy, OrbitData.Last().Vz);
//	}
//
//	int32 Index = 0;
//	for (; Index < OrbitData.Num() - 1; Index++)
//	{
//		if (InCurrentTime >= OrbitData[Index].time && InCurrentTime <= OrbitData[Index + 1].time)
//		{
//			break;
//		}
//	}
//
//	const FOrbitData& Start = OrbitData[Index];
//	const FOrbitData& End = OrbitData[Index + 1];
//	float Alpha = (InCurrentTime - Start.time) / (End.time - Start.time);
//
//	float Vx = FMath::Lerp(Start.Vx, End.Vx, Alpha);
//	float Vy = FMath::Lerp(Start.Vy, End.Vy, Alpha);
//	float Vz = FMath::Lerp(Start.Vz, End.Vz, Alpha);
//
//	return FVector(Vx, Vy, Vz);
//}

//线性位置变化
void ACesiumOrbitActor::GetInterpLoc(float Alpha)
{
	//float X = FMath::FInterpTo(Cur.X, Nex.X, Alpha,PositionScale);
	//float Y = FMath::FInterpTo(Cur.Y, Nex.Y, Alpha,PositionScale);
	//float Z = FMath::FInterpTo(Cur.Z, Nex.Z, Alpha,PositionScale);

	//return FVector(X, Y, Z);
	if (GeoRefSystem)
	{
		GeoRefSystem->GeographicToEngine(FGeographicCoordinates(CurrentData.x, CurrentData.y, CurrentData.z), CurrentEnginePoint);
		GeoRefSystem->GeographicToEngine(FGeographicCoordinates(NextData.x, NextData.y, NextData.z), NextEnginePoint);
		SetActorLocation(FMath::Lerp(CurrentEnginePoint, NextEnginePoint, Alpha));
	}



	/*float X = FMath::Lerp(Cur.X, Nex.X, Alpha);
	float Y = FMath::Lerp(Cur.Y, Nex.Y, Alpha);
	float Z = FMath::Lerp(Cur.Z, Nex.Z, Alpha);*/

	//return FVector(X, Y, Z);

	//return FMath::VInterpTo(Cur, Nex, Alpha, PositionScale);
}

//线性速度变化
FVector ACesiumOrbitActor::GetInterpVel(float Alpha)
{
	FVector CurrentVel(CurrentData.Vx, CurrentData.Vy, CurrentData.Vz);
	FVector NextVel(NextData.Vx, NextData.Vy, NextData.Vz);

	return FMath::Lerp(CurrentVel, NextVel, Alpha);
}

//将经纬高转换为XYZ位置信息
void ACesiumOrbitActor::ConvertAndSetLocation()
{
	if (GeoRefSystem)
	{
		GeoRefSystem->GeographicToEngine(FGeographicCoordinates(NextData.x, NextData.y, NextData.z), NextEnginePoint);
		SetActorLocation(NextEnginePoint);
	}
}

//卫星分系统爆炸位置线性移动
void ACesiumOrbitActor::MoveLocation(USceneComponent* Target, float MoveX, float MoveY, float MoveZ, float Alpha)
{
	FVector StartPosition = Target->GetRelativeLocation();
	FVector EndPosition = FVector(StartPosition.X + MoveX, StartPosition.Y + MoveY, StartPosition.Z + MoveZ);
	Target->SetRelativeLocation(FMath::Lerp(StartPosition, EndPosition, Alpha));

}

//卫星分系统归位
void ACesiumOrbitActor::ResetLocation(USceneComponent* Target, float Alpha)
{
	Target->SetRelativeLocation(FMath::Lerp(Target->GetRelativeLocation(), MainMesh->GetRelativeLocation(), Alpha));
}

