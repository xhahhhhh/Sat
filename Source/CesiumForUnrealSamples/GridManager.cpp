// Copyright 2020-2021 CesiumGS, Inc. and Contributors


#include "GridManager.h"

AGridManager::AGridManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGridManager::BeginPlay()
{
	GetDataInGridData();
	Super::BeginPlay();
}

void AGridManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

//初始化格网表格并存入数组
void AGridManager::InitGridData()
{
	GridData.Empty();

	if (GridDataTable)
	{
		TArray<FGridData*> Rows;
		GridDataTable->GetAllRows<FGridData>(TEXT("InitGridData"), Rows);
		for (const FGridData* Row : Rows)
		{
			GridData.Add(*Row);
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Row is nullptr"));
	}
}

//生成格网实例
AActor* AGridManager::SpawnGrid()
{
	UWorld* world = GetWorld();

	if (world)
	{
		AActor* Grid = world->SpawnActor<AActor>(GridClass, FVector::ZeroVector, FRotator::ZeroRotator);
		SpawnedGrid.Add(Grid);
		return Grid;
	}
	return nullptr;
}

//遍历数据并执行生成
void AGridManager::GetDataInGridData()
{
	InitGridData();

	for (const FGridData& Grid : GridData)
	{
		FVector V1(Grid.V1Lat, Grid.V1Long, Grid.Height+ GridHeight);
		FVector V2(Grid.V2Lat, Grid.V2Long, Grid.Height + GridHeight);
		FVector V3(Grid.V3Lat, Grid.V3Long, Grid.Height + GridHeight);
		FVector V4(Grid.V4Lat, Grid.V4Long, Grid.Height + GridHeight);
		FVector V5(Grid.V5Lat, Grid.V5Long, Grid.Height + GridHeight);
		FVector V6(Grid.V6Lat, Grid.V6Long, Grid.Height + GridHeight);
		FGridRow GridVertexs;
		GridVertexs.Points.Add(V1);
		GridVertexs.Points.Add(V2);
		GridVertexs.Points.Add(V3);
		GridVertexs.Points.Add(V4);
		GridVertexs.Points.Add(V5);
		GridVertexs.Points.Add(V6);
		GridDatas.Add(GridVertexs);
		//SpawnGrid(GridVertexs);
	}
}

