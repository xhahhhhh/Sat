
#include "SatelliteManager.h"

ASatelliteManager::ASatelliteManager()
{
	PrimaryActorTick.bCanEverTick = true;

	PrimaryActorTick.bStartWithTickEnabled = false;

	WebSocketComponent = CreateDefaultSubobject<UWebSocketComponent>(TEXT("WebSocketComponent"));

	//绑定socket回调
	WebSocketComponent->OnMessageReceived.AddDynamic(this, &ASatelliteManager::OnWebSocketMessage);
	WebSocketComponent->OnConnectionStateChanged.AddDynamic(this, &ASatelliteManager::OnConnectionStateChanged);
	WebSocketComponent->OnOrbitDataReceived.AddDynamic(this, &ASatelliteManager::OnOrbitDataReceived);
}

void ASatelliteManager::BeginPlay()
{

	//连接Socket后执行回调
	WebSocketComponent->ConnectToServer(URL);

	Super::BeginPlay();
	//RequestCommand(FirstCommand());

	//UpdateWithDuration(60.f);
}

void ASatelliteManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);



	//SatCounts = SatActors.Num();

	//DataCheckAccumulator += DeltaTime;
	//if (DataCheckAccumulator >= DATA_CHECK_INTERVAL)
	//{
	//	DataCheckAccumulator = 0.f;
	//	if (HasOrbitDataChanged())
	//	{
	//		CurrentDatas = PreviousDatas;
	//		PreviousDatas = WebSocketComponent->OrbitDatas;
	//		UpdateSatPrevLocAndCurLoc();
	//	}
	//}
}


void ASatelliteManager::OnWebSocketMessage(const FString& Message)
{
	UE_LOG(LogTemp, Warning, TEXT("Received in Actor: %s"), *Message);
}

void ASatelliteManager::OnConnectionStateChanged(EWebSocketConnectionState NewState)
{
	UE_LOG(LogTemp, Log, TEXT("Connection state changed to: %d"), (uint8)NewState);

	if (NewState == EWebSocketConnectionState::Connected)
	{
		UE_LOG(LogTemp, Log, TEXT("WebSocket connected, sending initial request..."));
		//RequestCommand(FirstCommand());
	}
	else if (NewState == EWebSocketConnectionState::Error)
	{
		UE_LOG(LogTemp, Error, TEXT("WebSocket connection error"));
	}
}

void ASatelliteManager::RequestCommand(const FString& Message)
{
	WebSocketComponent->SendCommand(Message);
}

void ASatelliteManager::OnOrbitDataReceived(const TArray<FOrbitData>& OrbitDataArray)
{
	UE_LOG(LogTemp, Log, TEXT("Received %d orbit data entries"), OrbitDataArray.Num());

	if (OrbitDataArray.Num() > 0)
	{
		//for (ACesiumOrbitActor* Actor : SatActors)
		//{
		//	Actor->CPPTimeLineComponent->Stop();
		//}
		//if (PreviousDatas == CurrentDatas)
		//{
		//	PreviousDatas = CurrentDatas;
		//	CurrentDatas = WebSocketComponent->OrbitDatas;
		//}
		PreviousDatas = CurrentDatas;
		CurrentDatas = WebSocketComponent->OrbitDatas;
		UpdateSatPrevLocAndCurLoc();
	}
}


void ASatelliteManager::UpdateWithDuration(float Duration)
{
	FTimerDelegate TimerDelegate;

	TimerDelegate.BindUFunction(this, FName("SpawnSatActors"), CurrentDatas);

	GetWorld()->GetTimerManager().SetTimer(
		SendCommandTimerHandle,
		TimerDelegate,
		Duration,
		true
	);
}


//通过接收的第一组数据生成卫星实例，手动执行
void ASatelliteManager::SpawnSatActors(const TArray<FOrbitData>& OrbitDatas)
{
	UWorld* world = GetWorld();
	if (!world || SatActors.Num() > 0)return;
	for (const FOrbitData& Data : OrbitDatas)
	{
		ACesiumOrbitActor* SatActor = world->SpawnActor<ACesiumOrbitActor>(SatClass, FVector(Data.x, Data.y, Data.z), FRotator::ZeroRotator);
		if (SatActor)
		{
			SatActors.Add(SatActor);
			SatActor->Id = Data.SatId;
			SatActor->CurrentData = Data;
			SatActor->NextData = Data;
			SatActor->ConvertAndSetLocation();
		}
	}

}

//判断卫星数据是否更新（已废弃）
bool ASatelliteManager::HasOrbitDataChanged()
{
	const TArray<FOrbitData>& NewDatas = WebSocketComponent->OrbitDatas;
	if (PreviousDatas.Num() == 0)return true;
	if (PreviousDatas.Num() != NewDatas.Num())return true;


	//for (int32 i = 0; i < NewDatas.Num(); i++)
	//{
	//	const FOrbitData& CurrentData = CurrentDatas[i];

	//	int32 NewDataIndex = FindOrbitDataIndex(CurrentData.SatId, NewDatas);
	//	if (NewDataIndex == INDEX_NONE)
	//	{
	//		bHasChanged = true;
	//		continue;
	//	}
	//	const FOrbitData& NewDataItem = NewDatas[NewDataIndex];
	//	if (CurrentData.HasPositionChanged(PreviousDatas[i]))
	//	{
	//		bHasChanged = true;
	//	}
	//}
	for (int32 i = 0; i < NewDatas.Num(); i++)
	{
		const FOrbitData& CurrentData = NewDatas[i];
		const FOrbitData& PreviousData = PreviousDatas[i];

		if (CurrentData.SatId != PreviousData.SatId)return true;

		const float PositionTolerance = 0.1f;
		if (FMath::Abs(CurrentData.x - PreviousData.x) > PositionTolerance ||
			FMath::Abs(CurrentData.y - PreviousData.y) > PositionTolerance ||
			FMath::Abs(CurrentData.z - PreviousData.z) > PositionTolerance)
		{
			return true;
		}
	}

	return false;
}

//更新卫星的CurrentData和NextData
void ASatelliteManager::UpdateSatPrevLocAndCurLoc()
{
	//存储卫星的唯一标识
	TMap<FString, FOrbitData> PrevDataMap;
	TMap<FString, FOrbitData> CurDataMap;
	for (const FOrbitData& Data : PreviousDatas)
		PrevDataMap.Add(Data.SatId, Data);
	for (const FOrbitData& Data : CurrentDatas)
		CurDataMap.Add(Data.SatId, Data);

	//遍历并通过标识更新卫星数据
	for (ACesiumOrbitActor* Actor : SatActors)
	{
		if (FOrbitData* PrevData = PrevDataMap.Find(Actor->CurrentData.SatId))
		{
			Actor->CurrentData = *PrevData;
		}
		if (FOrbitData* CurData = CurDataMap.Find(Actor->NextData.SatId))
		{
			Actor->NextData = *CurData;
		}
		ControlSatMovement(Actor, bIsRealtime);
		//Actor->ConvertAndSetLocation();
		//if (Actor->CPPTimeLineComponent)
		//{
		//	Actor->CPPTimeLineComponent->Play();
		//}
	}

	//for (ACesiumOrbitActor* Actor : SatActors)
	//{
	//	for (FOrbitData PrevData : PreviousDatas)
	//	{
	//		if (PrevData.SatId == Actor->CurrentData.SatId)
	//		{
	//			Actor->CurrentData = PrevData;
	//		}
	//	}
	//	for (FOrbitData CurData : CurrentDatas)
	//	{
	//		if (CurData.SatId == Actor->CurrentData.SatId)
	//		{
	//			Actor->NextData = CurData;
	//		}
	//	}
	//}
}

//通过存储前端的字段控制卫星的运动与暂停
void ASatelliteManager::ControlSatMovement(ACesiumOrbitActor* Actor, bool IsRealTime)
{
	if (IsRealTime)
	{
		Actor->CPPTimeLineComponent->Play();
	}
	else
	{
		Actor->CPPTimeLineComponent->Stop();
		Actor->ConvertAndSetLocation();
	}
}

//存储前端字段
void ASatelliteManager::ParseWebJson(const FString& Message)
{
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Message);

	//反序列化
	if (FJsonSerializer::Deserialize(Reader, JsonObject) && JsonObject.IsValid())
	{
		bIsRealtime = JsonObject->GetBoolField("isRealtime");
		Status = JsonObject->GetStringField("status");
		//bIsFastForward = JsonObject->GetBoolField("isRealtime");
	}
}

FString ASatelliteManager::FirstCommand()
{
	TSharedPtr<FJsonObject> DataObject = MakeShared<FJsonObject>();
	DataObject->SetBoolField("isRealtime", bIsRealtime);
	DataObject->SetBoolField("isFastForward", bIsFastForward);

	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(DataObject.ToSharedRef(), Writer);

	return OutputString;
}

int32 ASatelliteManager::FindOrbitDataIndex(const FString& SatId, const TArray<FOrbitData>& DataArray) const
{
	for (int32 i = 0; i < DataArray.Num(); i++)
	{
		if (DataArray[i].SatId == SatId)
		{
			return i;
		}
	}
	return INDEX_NONE;
}

//void ASatelliteManager::UpdateSatelliteActor(ACesiumOrbitActor* SatelliteActor, const FOrbitData& PrevData, const FOrbitData& CurrData)
//{
//	if (!SatelliteActor)return;
//	SatelliteActor->CurrentData = PrevData;
//	SatelliteActor->NextData = CurrData;
//}
