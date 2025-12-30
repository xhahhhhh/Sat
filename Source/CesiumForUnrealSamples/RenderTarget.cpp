// Copyright 2020-2021 CesiumGS, Inc. and Contributors


#include "RenderTarget.h"

// Sets default values
ARenderTarget::ARenderTarget()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ARenderTarget::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ARenderTarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

