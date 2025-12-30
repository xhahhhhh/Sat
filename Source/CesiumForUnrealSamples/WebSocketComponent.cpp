


#include "WebSocketComponent.h"

UWebSocketComponent::UWebSocketComponent()
{

	PrimaryComponentTick.bCanEverTick = true;
	ConnectionState = EWebSocketConnectionState::Disconnected;
}

void UWebSocketComponent::BeginPlay()
{
	Super::BeginPlay();

	FModuleManager::LoadModuleChecked<FWebSocketsModule>("WebSockets");

}

void UWebSocketComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	DisConnect();
}

void UWebSocketComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UWebSocketComponent::ConnectToServer(const FString& ServerURL)
{
	//判断连接状态
	if (WebSocket.IsValid() && WebSocket->IsConnected())
	{
		DisConnect();
	}

	//创建Socket
	WebSocket = FWebSocketsModule::Get().CreateWebSocket(ServerURL);

	if (!WebSocket.IsValid())
	{
		SetConnectionState(EWebSocketConnectionState::Error);
		return;
	}

	//绑定Socket回调
	WebSocket->OnConnected().AddUObject(this, &UWebSocketComponent::OnWebSocketConnected);
	WebSocket->OnConnectionError().AddUObject(this, &UWebSocketComponent::OnWebSocketConnectionError);
	WebSocket->OnMessage().AddUObject(this, &UWebSocketComponent::OnWebSocketMessageReceived);
	WebSocket->OnClosed().AddUObject(this, &UWebSocketComponent::OnWebSocketClosed);

	SetConnectionState(EWebSocketConnectionState::Connecting);
	WebSocket->Connect();

	//if (WebSocket->IsConnected())
	//{
	//	UE_LOG(LogTemp, Warning, TEXT("Web is Connected"));

	//}
}

//断开连接
void UWebSocketComponent::DisConnect()
{
	if (WebSocket.IsValid())
	{
		if (WebSocket->IsConnected())
		{
			WebSocket->Close();
		}
		WebSocket.Reset();
	}
}

//向Socket发送消息
void UWebSocketComponent::SendCommand(const FString& Message)
{
	if (WebSocket.IsValid() && WebSocket->IsConnected())
	{
		WebSocket->Send(Message);
	}
	else
	{
		return;
	}
}

//判断连接状态
bool UWebSocketComponent::IsConnected() const
{
	return WebSocket.IsValid() && WebSocket->IsConnected();
}

//解析Socket返回的字段并存入FOrbitData结构体数组
TArray<FOrbitData> UWebSocketComponent::ReturnDatasAndParse(const FString& JsonString)
{
	TArray<FOrbitData> OrbitDataArray;

	//创建一个Json对象
	TSharedPtr<FJsonObject> RootObject;
	//Reader读取接收的Json字符串
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonString);
	//反序列化存入Json对象
	if (FJsonSerializer::Deserialize(Reader, RootObject) && RootObject.IsValid())
	{
		const TArray<TSharedPtr<FJsonValue>>* DataArray;
		//获取数组域存入DataArray
		if (RootObject->TryGetArrayField("data", DataArray))
		{
			//预分配内存
			OrbitDataArray.Reserve(DataArray->Num());
			for (const TSharedPtr<FJsonValue>& DataValue : *DataArray)
			{
				//遍历并存储
				TSharedPtr<FJsonObject> DataObject = DataValue->AsObject();
				if (DataObject.IsValid())
				{
					FOrbitData OrbitData;
					OrbitData.FromJson(DataObject);
					OrbitDataArray.Add(OrbitData);
				}
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("JSON does not contain 'data' array field"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to parse JSON: %s"), *JsonString);
	}
	return OrbitDataArray;
}


void UWebSocketComponent::SetConnectionState(EWebSocketConnectionState State)
{
	if (ConnectionState != State)
	{
		ConnectionState = State;
		OnConnectionStateChanged.Broadcast(ConnectionState);
	}
}

void UWebSocketComponent::OnWebSocketConnected()
{
	SetConnectionState(EWebSocketConnectionState::Connected);
}

void UWebSocketComponent::OnWebSocketConnectionError(const FString& Error)
{
	SetConnectionState(EWebSocketConnectionState::Error);
	OnError.Broadcast(Error);
}

void UWebSocketComponent::OnWebSocketMessageReceived(const FString& Message)
{
	auto HandleMessageOnGameThread = [this, Message]()
		{
			OnMessageReceived.Broadcast(Message);
			HandleIncomingMessage(Message);
		};
	if (IsInGameThread())
	{
		HandleMessageOnGameThread();
	}
	else
	{
		AsyncTask(ENamedThreads::GameThread, [HandleMessageOnGameThread]() {
			HandleMessageOnGameThread(); });
	}

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, Message);
	}
}

void UWebSocketComponent::OnWebSocketClosed(int32 StatusCode, const FString& Reason, bool bWasClean)
{
	SetConnectionState(EWebSocketConnectionState::Disconnected);
}

//接收数据并广播已接收数据
void UWebSocketComponent::HandleIncomingMessage(const FString& Message)
{
	OrbitDatas = ReturnDatasAndParse(Message);

	if (OrbitDatas.Num() > 0)
	{
		OnOrbitDataReceived.Broadcast(OrbitDatas);
	}

}




