#pragma once
#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "OrbitDataStruct.generated.h"

//卫星基本信息
USTRUCT(BlueprintType)
struct FSatResponse
{
	GENERATED_BODY()
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString ts;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString satelliteId;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString satelliteName;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString satelliteType;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString launchStatus;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString noradCode;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString orbitNumber;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString orbitalPaneld;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString phaseId;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString constellationId;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString manufacturer;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString launchTime;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString satelliteLength;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString satelliteWidth;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString satelliteHeight;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString weight;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString hasAisPayload;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SatResponse")
	FString batch;

	bool FromJson(const TSharedPtr<FJsonObject>& JsonObject)
	{
		if (!JsonObject.IsValid())return false;
		ts = JsonObject->GetStringField("ts");
		satelliteId = JsonObject->GetStringField("satelliteId");
		satelliteName = JsonObject->GetStringField("satelliteName");
		satelliteType = JsonObject->GetStringField("satelliteType");
		launchStatus = JsonObject->GetStringField("launchStatus");
		noradCode = JsonObject->GetStringField("noradCode");
		orbitNumber = JsonObject->GetStringField("orbitNumber");
		orbitalPaneld = JsonObject->GetStringField("orbitalPaneld");
		phaseId = JsonObject->GetStringField("phaseId");
		constellationId = JsonObject->GetStringField("constellationId");
		manufacturer = JsonObject->GetStringField("manufacturer");
		launchTime = JsonObject->GetStringField("launchTime");
		satelliteLength = JsonObject->GetStringField("satelliteLength");
		satelliteWidth = JsonObject->GetStringField("satelliteWidth");
		satelliteHeight = JsonObject->GetStringField("satelliteHeight");
		weight = JsonObject->GetStringField("weight");
		hasAisPayload = JsonObject->GetStringField("hasAisPayload");
		batch = JsonObject->GetStringField("batch");

		return true;
	}
};

//结构体数据格式用于读取卫星数据
USTRUCT(BlueprintType)
struct FOrbitData : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	FString ts;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	FString SatId;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	FString SatState;

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit")
	//FString timestamp;

	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Orbit")
	//float time = 0.0f; // 时间

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	float x = 0.0;    // 位置 X

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	float y = 0.0;    // 位置 Y

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	float z = 0.0;    // 位置 Z

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	float Vx = 0.0;   // 速度 X

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	float Vy = 0.0;   // 速度 Y

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	float Vz = 0.0;   // 速度 Z

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Orbit")
	FSatResponse SatResponse;//基本信息


	bool FromJson(const TSharedPtr<FJsonObject>& JsonObject)
	{
		if (!JsonObject.IsValid())return false;

		ts = JsonObject->GetStringField("ts");
		SatId = JsonObject->GetStringField("satelliteId");
		SatState = JsonObject->GetStringField("status");
		x = JsonObject->GetNumberField("positionX");
		y = JsonObject->GetNumberField("positionY");
		z = JsonObject->GetNumberField("positionZ");
		Vx = JsonObject->GetNumberField("velocityX");
		Vy = JsonObject->GetNumberField("velocityY");
		Vz = JsonObject->GetNumberField("velocityZ");

		TSharedPtr<FJsonObject> ResponseObj = JsonObject->GetObjectField("satelliteBasicInfoResponse");
		SatResponse.FromJson(ResponseObj);

		return true;
	}

	bool operator==(const FOrbitData& Other) const
	{
		return SatId == Other.SatId &&
			FMath::IsNearlyEqual(x, Other.x, KINDA_SMALL_NUMBER) &&
			FMath::IsNearlyEqual(y, Other.y, KINDA_SMALL_NUMBER) &&
			FMath::IsNearlyEqual(z, Other.z, KINDA_SMALL_NUMBER) &&
			FMath::IsNearlyEqual(Vx, Other.Vx, KINDA_SMALL_NUMBER) &&
			FMath::IsNearlyEqual(Vy, Other.Vy, KINDA_SMALL_NUMBER) &&
			FMath::IsNearlyEqual(Vz, Other.Vz, KINDA_SMALL_NUMBER);
	}

	bool operator!=(const FOrbitData& Other) const
	{
		return !(*this == Other);
	}

	bool HasPositionChanged(const FOrbitData& Other, float Tolerance = 0.001f) const
	{
		return SatId == Other.SatId &&
			(FMath::Abs(x - Other.x) > Tolerance ||
				FMath::Abs(y - Other.y) > Tolerance ||
				FMath::Abs(z - Other.z) > Tolerance);
	}

	FVector GetPositionDelta(const FOrbitData& Other) const
	{
		return FVector(x - Other.x, y - Other.y, z - Other.z);
	}

	FVector GetPosition() const
	{
		return FVector(x, y, z);
	}

	FVector GetVelocity() const
	{
		return FVector(Vx, Vy, Vz);
	}
};


USTRUCT(BlueprintType)
struct FAntennaData : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Antenna")
	float angle = 0.0; // 时间

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Antenna")
	float gain = 0.0;    // 位置 X


};

//信关站数据结构体
USTRUCT(BlueprintType)
struct FDeviceInStation : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Device")
	FString StationName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Device")
	int32 KUCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Device")
	int32 QVCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Device")
	int32 CalculateBase;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Device")
	int32 BaseStation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Device")
	int32 CoreNet;
};

//轨迹数据格式
USTRUCT(BlueprintType)
struct FArcDetail : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arc")
	FString ArcID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arc")
	FString SatID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arc")
	FString TimeIn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Arc")
	FString TimeOut;
};

//告警信息数据格式
USTRUCT(BlueprintType)
struct FWarningDetail : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Warning")
	FString WarningID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Warning")
	FString WarningName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Warning")
	FString WarningObject;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Warning")
	int32 WarningLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Warning")
	FString WrongLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Warning")
	FString WarningTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Warning")
	FString WarningState;
};


