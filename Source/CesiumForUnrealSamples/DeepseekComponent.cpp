
#include "DeepseekComponent.h"

UDeepseekComponent::UDeepseekComponent()
{

	PrimaryComponentTick.bCanEverTick = true;

}
void UDeepseekComponent::BeginPlay()
{
	Super::BeginPlay();
	if (!SystemPrompt.IsEmpty())
	{
		AddSystemMessage(SystemPrompt);
	}
}

void UDeepseekComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UDeepseekComponent::SendMessage(const FString& Message)
{
	if (bIsProcessingRequest)
	{
		OnResponseFailed.Broadcast(Owner, "Request already in progress",false);
		return;
	}
	if (ApiKey.IsEmpty())
	{
		OnResponseFailed.Broadcast(Owner, "API Is Null", false);
		return;
	}

	if (Message.IsEmpty())
	{
		OnResponseFailed.Broadcast(GetOwner(), "Message is empty", false);
		return;
	}

	AddMessageToHistory(Message);
	bIsProcessingRequest = true;

	UVaRestSubsystem* VaRestSubsystem = GEngine->GetEngineSubsystem<UVaRestSubsystem>();
	if (!VaRestSubsystem)
	{
		OnResponseFailed.Broadcast(GetOwner(), "VaRest subsystem not found", false);
		bIsProcessingRequest = false;
		return;
	}

	CurrentRequest = VaRestSubsystem->ConstructVaRestRequest();
	CurrentRequest->SetURL(URL);
	CurrentRequest->SetVerb(EVaRestRequestVerb::POST);
	CurrentRequest->SetContentType(EVaRestRequestContentType::json);

	CurrentRequest->SetHeader("Authorization", FString::Printf(TEXT("Bearer %s"), *ApiKey));
	CurrentRequest->SetHeader("Content-Type", "application/json");

	UVaRestJsonObject* RequestJson = NewObject<UVaRestJsonObject>();
	ReturnRequestJson(RequestJson);

	CurrentRequest->SetRequestObject(RequestJson);
	CurrentRequest->OnRequestComplete.AddDynamic(this, &UDeepseekComponent::ReceiveResponse);
}

void UDeepseekComponent::ReturnRequestJson(UVaRestJsonObject* RequestJson)
{
	if (!RequestJson) return;

	RequestJson->SetStringField("model", ModelName);
	RequestJson->SetNumberField("max_tokens", MaxTokens);
	RequestJson->SetNumberField("temperature", Temperature);
	RequestJson->SetBoolField("stream", false);

	TArray<UVaRestJsonValue*> MessagesArray;

	for (const FString& Message : ConversationHistory)
	{
		TSharedPtr<FJsonObject> MessageObj = MakeShareable(new FJsonObject);
		MessageObj->SetStringField("role","user");
		MessageObj->SetStringField("content", Message);

		TSharedPtr<FJsonValue> JsonValue = MakeShareable(new FJsonValueObject(MessageObj));

		UVaRestJsonValue* MessageValue = NewObject<UVaRestJsonValue>();
		MessageValue->SetRootValue(JsonValue);
		MessagesArray.Add(MessageValue);
		//MessagesArray.Add(MakeShareable(new FJsonValueObject(MessageObj)));
	}
	RequestJson->SetArrayField("messages", MessagesArray);
}

void UDeepseekComponent::ClearHistroy()
{
	ConversationHistory.Empty();

	if (!SystemPrompt.IsEmpty())
	{
		AddSystemMessage(SystemPrompt);
	}
}

void UDeepseekComponent::AddSystemMessage(const FString& Message)
{
	for (int32 i = 0; i < ConversationHistory.Num(); i++)
	{
			ConversationHistory[i] = Message;
	}
	FString SystemMessage;
	SystemMessage = Message;
	ConversationHistory.Insert(SystemMessage, 0);
}

void UDeepseekComponent::AddMessageToHistory(const FString& Content)
{
	FString Message;
	Message = Content;

	ConversationHistory.Add(Message);
	ReserveConversation();
}

void UDeepseekComponent::ReserveConversation()
{
	while (ConversationHistory.Num() > MaxHistoryLength+1)
	{
		if (ConversationHistory.Num() > 0)
		{
			if (ConversationHistory.Num() > 1)
			{
				ConversationHistory.RemoveAt(1);
			}
			else
			{
				break;
			}
		}
		else
		{
			ConversationHistory.RemoveAt(0);
		}
	}
}

void UDeepseekComponent::ReceiveResponse(UVaRestRequestJSON* Request)
{
	bIsProcessingRequest = false;

	if (Request->GetResponseCode() == 200)
	{
		UVaRestJsonObject* ResponseJson = Request->GetRequestObject();

		if (ResponseJson)
		{
			AddMessageToHistory(ResponseJson->GetStringField("content"));
			OnResponseReceived.Broadcast(GetOwner(), "ReturnContent", true);
			return;
		}
	}

	//const int32 ResponseCode = Request->GetResponseCode();

	//if (ResponseCode == 200)
	//{
	//	UVaRestJsonObject* ResponseJson = Request->GetResponseObject();

	//	if (ResponseJson)
	//	{
	//		// 解析 Deepseek API 响应
	//		TArray<UVaRestJsonValue*> Choices = ResponseJson->GetArrayField("choices");
	//		if (Choices.Num() > 0)
	//		{
	//			UVaRestJsonObject* FirstChoice = Choices[0]->AsObject();
	//			if (FirstChoice)
	//			{
	//				UVaRestJsonObject* MessageObj = FirstChoice->GetObjectField("message");
	//				if (MessageObj)
	//				{
	//					FString Content = MessageObj->GetStringField("content");
	//					FString Role = MessageObj->GetStringField("role");

	//					// 添加助理回复到历史
	//					AddAssistantMessageToHistory(Content);
	//					OnResponseReceived.Broadcast(GetOwner(), Content, true);
	//					return;
	//				}
	//			}
	//		}
	//	}

	//	OnResponseFailed.Broadcast(GetOwner(), "Failed to parse response", false);
	//}
	//else
	//{
	//	FString ErrorMessage = FString::Printf(TEXT("HTTP Error: %d"), ResponseCode);
	//	UVaRestJsonObject* ResponseJson = Request->GetResponseObject();

	//	if (ResponseJson)
	//	{
	//		UVaRestJsonObject* ErrorObj = ResponseJson->GetObjectField("error");
	//		if (ErrorObj)
	//		{
	//			FString ErrorMsg = ErrorObj->GetStringField("message");
	//			if (!ErrorMsg.IsEmpty())
	//			{
	//				ErrorMessage = ErrorMsg;
	//			}
	//		}
	//	}

	//	OnResponseFailed.Broadcast(GetOwner(), ErrorMessage, false);
	//}
}





