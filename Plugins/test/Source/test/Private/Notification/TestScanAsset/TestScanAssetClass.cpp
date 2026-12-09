// Fill out your copyright notice in the Description page of Project Settings.


#include "Notification/TestScanAsset/TestScanAssetClass.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Notification/TestScanAsset/TestSyncAssetTask.h"


// Sets default values
ATestScanAssetClass::ATestScanAssetClass()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ATestScanAssetClass::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATestScanAssetClass::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATestScanAssetClass::StartScanAssetTask()
{
	// 2. 用 AssetRegistry 获取资产列表（同步，但极快，不加载资产）
	FAssetRegistryModule& AssetRegistryModule = 
		FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

	TArray<FAssetData> AssetDataList;
	AssetRegistry.GetAssetsByPath(
		FName(*CustomDirectory.Directory.Path), 
		AssetDataList, 
		CustomDirectory.bRecursive
	);

	if (AssetDataList.Num() == 0) return;

	// 3. 启动异步任务
	TSharedPtr<FAssetSyncTask> Task = MakeShared<FAssetSyncTask>(MoveTemp(AssetDataList), BatchSize);
    
	// 持有引用，避免任务被 GC（放在模块成员或管理器成员中）
	ActiveSyncTask = Task;
	Task->Start();
	
}

