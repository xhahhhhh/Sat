// Copyright 2020-2021 CesiumGS, Inc. and Contributors

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrbitDataStruct.h"
#include "CarRoute.generated.h"

UCLASS()
class CESIUMFORUNREALSAMPLES_API ACarRoute : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACarRoute();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 引用数据表
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Orbit")
	UDataTable* OrbitDataTable = nullptr;

	UPROPERTY(EditAnywhere, Category = "Orbit")
	float PositionScale = 1.0f;

private:
	//void InitializeOrbitData(); // 初始化轨道数据
	//FVector GetInterpolatedLocation(float InCurrentTime) const;
	//FVector GetInterpolatedVelocity(float InCurrentTime) const;

	TArray<FOrbitData> OrbitData;
	float CurrentTime;
	float TotalOrbitTime;
};
