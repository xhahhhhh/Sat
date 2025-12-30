// Copyright 2020-2021 CesiumGS, Inc. and Contributors

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Components/WidgetComponent.h"
#include "DeepseekComponent.h"
#include "MetaHumanCharacter.generated.h"

UCLASS()
class CESIUMFORUNREALSAMPLES_API AMetaHumanCharacter : public ACharacter
{
	GENERATED_BODY()

public:

	AMetaHumanCharacter();
protected:
	virtual void BeginPlay() override;
public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UDeepseekComponent* DeepSeekCompenent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Widget")
	UWidgetComponent* Widget;

	UPROPERTY(BlueprintAssignable, Category = "DeepSeek")
	FOnDeepSeekResponse OnDeepseekResponseReceived;

	UFUNCTION(BlueprintCallable, Category = "DeepSeek")
	void SendMessageToDeepseek(const FString& Message);

	UFUNCTION(BlueprintCallable, Category = "DeepSeek")
	void ClearHistoryDialog();

	UFUNCTION(BlueprintCallable, Category = "DeepSeek")
	FString GetLatestAssistantResponse() const;

	UFUNCTION(BlueprintCallable, Category = "DeepSeek")
	bool IsProcessingRequest() const;

	UFUNCTION(BlueprintCallable, Category = "DeepSeek")
	void SetSystemPrompt(const FString& NewSystemPrompt);

private:

	UPROPERTY()
	FString CachedLatestResponse;

	UFUNCTION()
	void HandleDeepseekPresponse(AActor* RequestingActor,const FString& ResponseMessage,bool bWasSuccessful);

	UFUNCTION()
	void HandleDeepseekResponseFailed(AActor* RequestingActor, const FString& ErrorMessage, bool bWasSuccessful);

};
