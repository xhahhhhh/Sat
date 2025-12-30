
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IWebSocket.h"
#include "WebSocketsModule.h"
#include "Modules/ModuleManager.h"
#include "OrbitDataStruct.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "WebSocketComponent.generated.h"

//Socket连接状态枚举
UENUM(BlueprintType)
enum class EWebSocketConnectionState :uint8
{
	Disconnected UMETA(DisplayName = "Disconnected"),
	Connecting UMETA(DisplayName = "Connecting"),
	Connected UMETA(DisplayName = "Connected"),
	Error UMETA(DisplayName = "Error")
};

//Socket返回代理
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWebSocketMessage, const FString&, Message);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOrbitDataReceived, const TArray<FOrbitData>&, OrbitData);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWebSocketConnectionStateChanged,EWebSocketConnectionState,NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWebSocketError, const FString&, ErrorMessage);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class CESIUMFORUNREALSAMPLES_API UWebSocketComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UWebSocketComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	//Socket执行操作
	UFUNCTION(BlueprintCallable, Category = "WebSocket")
	void ConnectToServer(const FString& ServerURL);

	UFUNCTION(BlueprintCallable, Category = "WebSocket")
	void DisConnect();

	UFUNCTION(BlueprintCallable, Category = "WebSocket")
	void SendCommand(const FString& Message);

	UFUNCTION(BlueprintCallable, Category = "WebSocket")
	bool IsConnected() const;

	//查询连接状态
	UFUNCTION(BlueprintCallable, Category = "WebSocket")
	EWebSocketConnectionState GetConnectionState() const { return ConnectionState; }

	//解析返回数据字段
	UFUNCTION(BlueprintCallable, Category = "WebSocket|WordEntries")
	TArray<FOrbitData> ReturnDatasAndParse(const FString& JsonString);

public:
	//Socket回调代理
	UPROPERTY(BlueprintAssignable, Category = "WebSocket")
	FOnWebSocketMessage OnMessageReceived;

	UPROPERTY(BlueprintAssignable, Category = "WebSocket")
	FOnOrbitDataReceived OnOrbitDataReceived;

	UPROPERTY(BlueprintAssignable, Category = "WebSocket")
	FOnWebSocketConnectionStateChanged OnConnectionStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "WebSocket")
	FOnWebSocketError OnError;
public:
	//存储数据
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Datas")
	TArray<FOrbitData> OrbitDatas;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Datas")
	EWebSocketConnectionState ConnectionState;
private:
	//Socket指针
	TSharedPtr<IWebSocket> WebSocket;

	void SetConnectionState(EWebSocketConnectionState State);

	//Socket回调函数
	void OnWebSocketConnected();
	void OnWebSocketConnectionError(const FString& Error);
	void OnWebSocketMessageReceived(const FString& Message);
	void OnWebSocketClosed(int32 StatusCode, const FString& Reason, bool bWasClean);

	void HandleIncomingMessage(const FString& Message);
};
