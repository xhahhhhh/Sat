// Copyright 2020-2021 CesiumGS, Inc. and Contributors

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridData.h"
#include "GridManager.generated.h"

USTRUCT(BlueprintType)
struct FGridRow {
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FVector> Points;
};

UCLASS()
class CESIUMFORUNREALSAMPLES_API AGridManager : public AActor
{
	GENERATED_BODY()
	
public:	
	AGridManager();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	//生成的格网实例类
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	TSubclassOf<AActor> GridClass;

	//生成格网函数，蓝图调用
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	TArray<AActor*> SpawnedGrid;

	//存储的格网数据
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Config")
	TArray<FGridRow> GridDatas;

	//数据表格
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	UDataTable* GridDataTable = nullptr;

	//自定义格网高度
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	float GridHeight;

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	//int32 GridCount;

	//顶点数据
	TArray<FGridData> GridData;

	void InitGridData();

	UFUNCTION(BlueprintCallable)
	AActor* SpawnGrid();

	void GetDataInGridData();
	
};
