// Copyright 2020-2021 CesiumGS, Inc. and Contributors

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WebSocketComponent.h"
#include "CesiumOrbitActor.h"
#include "SatelliteManager.generated.h"

UCLASS()
class CESIUMFORUNREALSAMPLES_API ASatelliteManager : public AActor
{
	GENERATED_BODY()
	
public:	
	ASatelliteManager();

	//Socket地址，手动填写
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "URL")
	FString URL;

	//WebSocket组件
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "WebSocketComponent")
	UWebSocketComponent* WebSocketComponent;

	//生成的卫星实例类
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SatClass")
	TSubclassOf<ACesiumOrbitActor> SatClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command")
	FString CommandString = TEXT("{\"isFastForward\":false}");

	float DataCheckAccumulator = 0.f;
	const float DATA_CHECK_INTERVAL = 10.f;

	//存储的上一次的数据以及最新数据
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Datas")
	TArray<FOrbitData> CurrentDatas;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Datas")
	TArray<FOrbitData> PreviousDatas;

	//存储已生成的实例类
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatActors")
	TArray<ACesiumOrbitActor*> SatActors;

	UPROPERTY(VisibleAnywhere, Category = "SatActors")
	int32 SatCounts;

	//前端返回的未处理字段
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Command")
	FString ValuesFromWeb;

	//接收前端返回的字段
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Command")
	bool bIsRealtime = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Command")
	FString Status;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Command")
	bool bIsFastForward = false;

	FTimerHandle SendCommandTimerHandle;


protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	//Socket回调
	UFUNCTION()
	void OnWebSocketMessage(const FString& Message);

	UFUNCTION()
	void OnConnectionStateChanged(EWebSocketConnectionState NewState);

	UFUNCTION(BlueprintCallable)
	void RequestCommand(const FString& Message);

	UFUNCTION(BlueprintCallable)
	void OnOrbitDataReceived(const TArray<FOrbitData>& OrbitDataArray);

	UFUNCTION(BlueprintCallable)
	void SpawnSatActors(const TArray<FOrbitData>& OrbitDatas);

	UFUNCTION(BlueprintCallable)
	void ParseWebJson(const FString& Message);

	//卫星数据更新
	void UpdateWithDuration(float Duration);

	bool HasOrbitDataChanged();

	void UpdateSatPrevLocAndCurLoc();

	void ControlSatMovement(ACesiumOrbitActor* Actor,bool IsRealTime);

	FString FirstCommand();

private:
	int32 FindOrbitDataIndex(const FString& SatId,const TArray<FOrbitData>& DataArray) const;

	/*void UpdateSatelliteActor(ACesiumOrbitActor* SatelliteActor,const FOrbitData& PrevData,const FOrbitData& CurrData);*/
};
