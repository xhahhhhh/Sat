#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GridData.generated.h"

USTRUCT(BlueprintType)
struct FGridData : public FTableRowBase
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float GridID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V1Lat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V1Long;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V2Lat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V2Long;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V3Lat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V3Long;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V4Lat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V4Long;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V5Lat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V5Long;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V6Lat;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float V6Long;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Grid")
    float Height;

};