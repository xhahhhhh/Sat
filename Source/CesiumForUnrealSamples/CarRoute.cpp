// Copyright 2020-2021 CesiumGS, Inc. and Contributors


#include "CarRoute.h"

// Sets default values
ACarRoute::ACarRoute()
{
    // Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
    PrimaryActorTick.bCanEverTick = true;
    CurrentTime = 0.0f;
    TotalOrbitTime = 0.0f;

}

// Called when the game starts or when spawned
void ACarRoute::BeginPlay()
{
    Super::BeginPlay();
    //InitializeOrbitData(); // 初始化轨道数据

    //if (OrbitData.Num() > 0)
    //{
    //    const auto& First = OrbitData[0];
    //    FVector StartLoc = FVector(First.x, First.y, First.z) * PositionScale;
    //    SetActorLocation(StartLoc);
    //}
}

// Called every frame
void ACarRoute::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    //CurrentTime += DeltaTime * 1;
    //if (CurrentTime > TotalOrbitTime)
    //{
    //    CurrentTime -= TotalOrbitTime; // 循环轨道
    //}

    //// 获取插值后的位置和速度
    //FVector NewLocation = GetInterpolatedLocation(CurrentTime);
    //FVector NewVelocity = GetInterpolatedVelocity(CurrentTime);
    //// 更新位置（可以根据速度调整位置）
    //SetActorLocation(NewLocation);
}

//void ACarRoute::InitializeOrbitData()
//{
//    OrbitData.Empty();
//    /* OrbitData.Add({ 0, 188486.592129, 372621.797041, 500, 0, 0, 0 });
//     OrbitData.Add({ 60, 191934.329295, 382507.036469, 500, 57.462286, 164.753990, 0 });
//     OrbitData.Add({ 120, 194842.121842, 391065.226175, 500, 48.463209, 142.636495, 0 });
//     OrbitData.Add({ 180, 198555.955713, 402109.058517, 500, 61.897231, 184.063872, 0 });*/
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
//                /* UE_LOG(LogTemp, Log, TEXT("Time: %f, X: %f, Y: %f, Z: %f, Vx: %f, Vy: %f, Vz: %f"),
//                     Row->time, Row->x, Row->y, Row->z, Row->Vx, Row->Vy, Row->Vz);*/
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
//
//FVector ACarRoute::GetInterpolatedLocation(float InCurrentTime) const
//{
//    if (OrbitData.Num() < 2)
//    {
//        // UE_LOG(LogTemp, Warning, TEXT("OrbitData is not loaded or has insufficient points."));
//        return FVector::ZeroVector;
//    }
//
//    if (InCurrentTime < OrbitData[0].time)
//    {
//        return FVector(OrbitData[0].x, OrbitData[0].y, OrbitData[0].z) * PositionScale;
//    }
//    if (InCurrentTime > OrbitData.Last().time)
//    {
//        return FVector(OrbitData.Last().x, OrbitData.Last().y, OrbitData.Last().z) * PositionScale;
//    }
//
//    int32 Index = 0;
//    for (; Index < OrbitData.Num() - 1; Index++)
//    {
//        if (InCurrentTime >= OrbitData[Index].time && InCurrentTime <= OrbitData[Index + 1].time)
//        {
//            break;
//        }
//    }
//
//    const FOrbitData& Start = OrbitData[Index];
//    const FOrbitData& End = OrbitData[Index + 1];
//    float Alpha = (InCurrentTime - Start.time) / (End.time - Start.time);
//
//    float X = FMath::Lerp(Start.x, End.x, Alpha);
//    float Y = FMath::Lerp(Start.y, End.y, Alpha);
//    float Z = FMath::Lerp(Start.z, End.z, Alpha);
//
//    return FVector(X, Y, Z) * PositionScale;
//}
//
//FVector ACarRoute::GetInterpolatedVelocity(float InCurrentTime) const
//{
//    if (OrbitData.Num() < 2)
//    {
//        //UE_LOG(LogTemp, Warning, TEXT("OrbitData is not loaded or has insufficient points."));
//        return FVector::ZeroVector;
//    }
//
//    if (InCurrentTime < OrbitData[0].time)
//    {
//        return FVector(OrbitData[0].Vx, OrbitData[0].Vy, OrbitData[0].Vz);
//    }
//    if (InCurrentTime > OrbitData.Last().time)
//    {
//        return FVector(OrbitData.Last().Vx, OrbitData.Last().Vy, OrbitData.Last().Vz);
//    }
//
//    int32 Index = 0;
//    for (; Index < OrbitData.Num() - 1; Index++)
//    {
//        if (InCurrentTime >= OrbitData[Index].time && InCurrentTime <= OrbitData[Index + 1].time)
//        {
//            break;
//        }
//    }
//
//    const FOrbitData& Start = OrbitData[Index];
//    const FOrbitData& End = OrbitData[Index + 1];
//    float Alpha = (InCurrentTime - Start.time) / (End.time - Start.time);
//
//    float Vx = FMath::Lerp(Start.Vx, End.Vx, Alpha);
//    float Vy = FMath::Lerp(Start.Vy, End.Vy, Alpha);
//    float Vz = FMath::Lerp(Start.Vz, End.Vz, Alpha);
//
//    return FVector(Vx, Vy, Vz);
//}