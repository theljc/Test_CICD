// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TestScanAssetClass.generated.h"

class FAssetSyncTask;

USTRUCT()
struct FCustomDirectory
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, meta = (ContentDir))
	FDirectoryPath Directory;

	UPROPERTY(EditAnywhere)
	bool bRecursive;
};

UCLASS()
class TEST_API ATestScanAssetClass : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ATestScanAssetClass();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable)
	void StartScanAssetTask();

	UPROPERTY(EditAnywhere)
	FCustomDirectory CustomDirectory;

	UPROPERTY(EditAnywhere)
	int32 BatchSize = 32;
	
	TSharedPtr<FAssetSyncTask> ActiveSyncTask;
	
};
