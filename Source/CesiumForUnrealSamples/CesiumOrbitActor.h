// Copyright 2020-2021 CesiumGS, Inc. and Contributors

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrbitDataStruct.h"
#include "GeoReferencingSystem.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TimelineComponent.h"
#include <vector>
#include "CesiumOrbitActor.generated.h"

struct GridInfo {
	int64 Id;   //当前网格ID
	FVector Vertex;  //当前网格顶点
	float Length;  //当前网格的长度
	float Width;  //当前网格的宽度
	FColor GColor;  //当前网格的颜色
	float Power;  //当前网格的能量值
	int8 Type;  //当前网格材质类型
	float PathLoss = FLT_MAX; //路损大小
	//std::vector<RayInfo> RayVector; //当前网格中的射线
};

UCLASS()
class CESIUMFORUNREALSAMPLES_API ACesiumOrbitActor : public AActor
{
	GENERATED_BODY()

public:

	// Sets default values for this actor's properties
	ACesiumOrbitActor();

	AGeoReferencingSystem* GeoRefSystem = AGeoReferencingSystem::GetGeoReferencingSystem(GetWorld());

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


public:
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	FString Id;

	//传输的经纬高位置
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Rendering)
	FVector projectedPoint;

	//根据经纬高转为的XYZ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Rendering)
	FVector enginePoint;

	// 轨迹数据表
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Orbit")
	UDataTable* OrbitDataTable = nullptr;

	// 天线数据表
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Orbit")
	UDataTable* AntennaDataTable = nullptr;

	//时间戳数据表
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Time")
	UDataTable* TimeStampDataTable = nullptr;

	//指向的信关站信息
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "DeviceInStation")
	FDeviceInStation DeviceInStationInfo;

	//弧段信息
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "ArcDetail")
	FArcDetail ArcDetailInfo;

	//告警信息
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "WarningDetail")
	FWarningDetail WarningDetailInfo;

	//创建rendertarget1
	UPROPERTY(EditAnywhere, Category = "Heatmap")
	class UTextureRenderTarget2D* RenderTarget1;

	//创建rendertarget1位置
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Rendering)
	FVector RenderTargetPoint1;

	std::vector<std::vector<FVector>> mVertex1;
	std::vector<std::vector<GridInfo>> mRoadGrid1;

	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "Orbit")
	float PositionScale = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Orbit")
	bool type = false;

	USceneComponent* Root;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "MainMesh")
	UStaticMeshComponent* MainMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Timer")
	FTimerHandle MoveTimerHandle;

	//分系统爆炸函数（蓝图调用）
	UFUNCTION(BlueprintCallable)
	void MoveLocation(USceneComponent* Target, float MoveX, float MoveY, float MoveZ, float Alpha);

	UFUNCTION(BlueprintCallable)
	void ResetLocation(USceneComponent* Target, float Alpha);

	//卫星位置经纬高以及转换的XYZ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit")
	TArray<FOrbitData> OrbitData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit")
	FOrbitData CurrentData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit")
	FOrbitData NextData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	FVector CurrentEnginePoint;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	FVector NextEnginePoint;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	FVector InterpPoint;

	float CurrentAlpha;

	//连线位置
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Spline")
	FVector SatLoc;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Spline")
	FVector StationLoc;

	void GetInterpLoc(float Alpha);
	FVector GetInterpVel(float Alpha);

	void ConvertAndSetLocation();

public:
	//卫星运动组件（运用Timeline组件）
	UTimelineComponent* CPPTimeLineComponent;

	UPROPERTY(EditAnywhere, Category = "TimeLine")
	UCurveFloat* TimeLineCurve;

	FOnTimelineFloat TimeLineProgress;
	FOnTimelineEvent TimelineFinished;

	//Timeline回调
	UFUNCTION()
	void HandleTimeLine(float Value);

	//Timeline结束回调
	UFUNCTION()
	void TimeLineFinished();
private:

	// 绘制热力图格网
	void DrawHeatmap1(FVector StartPoint, FVector EndPoint, std::vector<std::vector<GridInfo>>& RoadGrid);

	float GetGain(float angle);
	FVector MStartPoint; // 起始点
	FVector MEndPoint;   // 结束点

	/*bool isCalc;*/
	/*void DrawGrid(FVector StartPoint, FVector EndPoint, int Type);*/
	void GetPoint(FVector StartPoint, FVector EndPoint, int32 SamplePerMeter, std::vector<std::vector<FVector>>& Vertex, std::vector<std::vector<GridInfo>>& RoadGrid);

	//void SetPoint(FVector ColorPoint, std::vector<std::vector<GridInfo>>& RoadGrid);

	//void InitializeOrbitData(); // 初始化轨道数据

	//FVector GetInterpolatedLocation(float InCurrentTime) const;
	//FVector GetInterpolatedVelocity(float InCurrentTime) const;

	float CurrentTime;
	float TotalOrbitTime = 60.f;
	//std::vector<std::vector<GridInfo>> RoadGrid;

};

