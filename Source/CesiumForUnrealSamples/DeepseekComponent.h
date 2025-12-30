// Copyright 2020-2021 CesiumGS, Inc. and Contributors

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VaRestSubsystem.h"
#include "VaRestJsonObject.h"
#include "VaRestJsonValue.h"
#include "VaRestRequestJSON.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonWriter.h"
#include "Serialization/JsonSerializer.h"
#include "Engine/Engine.h"
#include "Delegates/DelegateCombinations.h"
#include "DeepseekComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnDeepSeekResponse, 
	AActor*, RequestingActor,
	const FString&, ResponseMessage,
	bool, bWasSuccessful);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class CESIUMFORUNREALSAMPLES_API UDeepseekComponent : public UActorComponent
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:	
	UDeepseekComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	AActor* Owner = GetOwner();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FString URL;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FString ApiKey;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FString APIEndpoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FString ModelName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	FString SystemPrompt;

	UPROPERTY(EditAnywhere, Category = "Config")
	float Temperature = .7f;

	UPROPERTY(EditAnywhere, Category = "Config")
	int32 MaxTokens = 2048;

	UPROPERTY(EditAnywhere, Category = "Config")
	bool bIsProcessingRequest;

	UPROPERTY(EditAnywhere, Category = "Config")
	int32 MaxHistoryLength =10;

	UPROPERTY()
	UVaRestRequestJSON* CurrentRequest;

	UPROPERTY(BlueprintAssignable, Category = "DeepSeek AI")
	FOnDeepSeekResponse OnResponseReceived;

	UPROPERTY(BlueprintAssignable, Category = "DeepSeek AI")
	FOnDeepSeekResponse OnResponseFailed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "DeepSeek State", meta = (AllowPrivateAccess = "true"))
	TArray<FString> ConversationHistory;

	UFUNCTION(BlueprintCallable, Category = "Dialog")
	void SendMessage(const FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Dialog")
	void ReturnRequestJson(UVaRestJsonObject* RequestJson);

	void ClearHistroy();

	void AddSystemMessage(const FString& Message);
private:
	void AddMessageToHistory(const FString& Content);
	void ReserveConversation();

	void ReceiveResponse(UVaRestRequestJSON* Request);
};
