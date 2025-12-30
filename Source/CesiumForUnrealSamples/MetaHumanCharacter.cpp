// Copyright 2020-2021 CesiumGS, Inc. and Contributors


#include "MetaHumanCharacter.h"

AMetaHumanCharacter::AMetaHumanCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	DeepSeekCompenent = CreateDefaultSubobject<UDeepseekComponent>(TEXT("DeepSeekComponent"));
	Widget = CreateDefaultSubobject<UWidgetComponent>(TEXT("Widget"));
}

void AMetaHumanCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (DeepSeekCompenent)
	{
		DeepSeekCompenent->OnResponseReceived.AddDynamic(this, &AMetaHumanCharacter::HandleDeepseekPresponse);
		DeepSeekCompenent->OnResponseFailed.AddDynamic(this, &AMetaHumanCharacter::HandleDeepseekResponseFailed);
	}

}

void AMetaHumanCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMetaHumanCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AMetaHumanCharacter::SendMessageToDeepseek(const FString& Message)
{
	if (DeepSeekCompenent && !Message.IsEmpty())
	{
		DeepSeekCompenent->SendMessage(Message);
	}
}

void AMetaHumanCharacter::ClearHistoryDialog()
{
	if (DeepSeekCompenent)
	{
		DeepSeekCompenent->ClearHistroy();
		CachedLatestResponse = FString();
	}
}

FString AMetaHumanCharacter::GetLatestAssistantResponse() const
{
	if (DeepSeekCompenent)
	{
		return DeepSeekCompenent->ConversationHistory[DeepSeekCompenent->ConversationHistory.Num()-1];
	}
	else
	{
		return FString();
	}
}

bool AMetaHumanCharacter::IsProcessingRequest() const
{
	if (DeepSeekCompenent)
	{
		return false;
	}
	return false;
}

void AMetaHumanCharacter::SetSystemPrompt(const FString& NewSystemPrompt)
{
	if (DeepSeekCompenent)
	{
		DeepSeekCompenent->SystemPrompt = NewSystemPrompt;
		DeepSeekCompenent->AddSystemMessage(NewSystemPrompt);
	}
}

void AMetaHumanCharacter::HandleDeepseekPresponse(AActor* RequestingActor, const FString& ResponseMessage, bool bWasSuccessful)
{
	if (bWasSuccessful)
	{
		CachedLatestResponse = ResponseMessage;

		//OnDeepseekResponseReceived.Broadcast(this,ResponseMessage.true);
	}

}

void AMetaHumanCharacter::HandleDeepseekResponseFailed(AActor* RequestingActor, const FString& ErrorMessage, bool bWasSuccessful)
{
}

