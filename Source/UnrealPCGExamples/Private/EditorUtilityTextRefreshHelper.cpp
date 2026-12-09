// Fill out your copyright notice in the Description page of Project Settings.

#include "EditorUtilityTextRefreshHelper.h"

#include "MyTestStyle.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Log/CustomLog.h"
#include "Settings/TestSettings.h"
#include "Misc/PackageName.h"             // For FPackageName::LongPackageNameToFilename


void UEditorUtilityTextRefreshHelper::TestNode_Internal()
{
	if (GEngine) {
		const int32 AlwaysAddKey = -1;

		GEngine->AddOnScreenDebugMessage(AlwaysAddKey,
			5.0f,
			FColor::Purple,
			TEXT("Hello World!")
		);
	}
}

TArray<UObject*> UEditorUtilityTextRefreshHelper::TestPrint(bool bRecursive)
{
	const UTestSettings* Settings = GetDefault<UTestSettings>();
	FString Path = Settings->SaveDirectory.Path;

	TArray<UObject*> Objects;
	
	IAssetRegistry& AssetRegistry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry").Get();
	TArray<FAssetData> AssetDataList;
	AssetRegistry.GetAssetsByPath(FName(*Path), AssetDataList, bRecursive);
			
	for (const FAssetData& AssetData : AssetDataList)
	{
		Objects.Add(AssetData.GetAsset());
	}
	
	return Objects;
}

void UEditorUtilityTextRefreshHelper::TestMetaData(UObject* obj)
{
	if (!IsValid(obj)) return;
	TMap<FName, FString>* m = UMetaData::GetMapForObject(obj);
	if (!m) return;
	auto a = obj->GetOutermost();
	auto b = a->GetMetaData();
	// for (auto i : *m)
	// {
	// 	UE_LOG(LogTemp, Warning, TEXT("Key:%s ///// Value:%s"), *i.Key.ToString(), *i.Value);
	// }
	for (auto i : b->ObjectMetaDataMap)
	{
		if (i.Key.Get())
		{
			UE_LOG(LogTemp, Warning, TEXT("Obj:%s"), *i.Key.Get()->GetName());
		}

		for (auto j : i.Value)
		{
			UE_LOG(LogTemp, Warning, TEXT("Key:%s //// Value:%s \n"), *j.Key.ToString(), *j.Value);
		}
	}
}

void UEditorUtilityTextRefreshHelper::AddCustomTag(UObject* Asset)
{
	int32 NewParam = 454;
	TMap<UObject*, TArray<FAssetRegistryTag>> ExtraTags;
	ExtraTags.FindOrAdd(Asset).Add(FAssetRegistryTag(
		"ExtraTag", 
		FString::FromInt(NewParam),
		FAssetRegistryTag::ETagType::TT_Numerical));
	UE_LOG(LogTemp, Warning, TEXT("Added custom tag to %s"), *Asset->GetName())
}

void UEditorUtilityTextRefreshHelper::TestTaskGraph()
{
	// 创建一个任务并在后台AnyThread中执行
	FGraphEventRef Event = FFunctionGraphTask::CreateAndDispatchWhenReady([]()
		{
			UE_LOG(LogTemp, Display, TEXT("Main task"));
			FPlatformProcess::Sleep(5.f); // pause for a bit to let waiting start
		}
	);
	check(!Event->IsComplete());

	// 在主线程中等待该任务完成
	Event->Wait(ENamedThreads::GameThread);
	UE_LOG(LogTemp, Display, TEXT("Over1 ..."));


	// 同时创建多个任务
	FGraphEventArray Tasks;
	for (int i = 0; i < 10; ++i)
	{
		Tasks.Add(FFunctionGraphTask::CreateAndDispatchWhenReady([i]()
		{
			UE_LOG(LogTemp, Display, TEXT("Task %d"), i);
		}));
	}

	// 在主线程中等待所有任务完成
	FTaskGraphInterface::Get().WaitUntilTasksComplete(MoveTemp(Tasks), ENamedThreads::GameThread);
	UE_LOG(LogTemp, Display, TEXT("Over2 ..."));

}

void UEditorUtilityTextRefreshHelper::TestTaskSystem()
{
	// 任务事件
	UE::Tasks::FTaskEvent Event{ UE_SOURCE_LOCATION };
	// 单个任务
	UE::Tasks::TTask<int32> TestTask = UE::Tasks::Launch(
		UE_SOURCE_LOCATION,
		[]
		{
			UE_LOG(LogTemp, Log, TEXT("Test Task"));
			// 嵌套任务，内部任务完成后，外部任务才可完成
			UE::Tasks::FTask TestTask2 = UE::Tasks::Launch(UE_SOURCE_LOCATION, []{ UE_LOG(LogTemp, Log, TEXT("TestTask 2")); });
			UE::Tasks::AddNested(TestTask2);
			return 42;
		},
		Event // 拦截任务执行，直到显示触发
	);

	// 显示触发任务事件
	Event.Trigger();
	UE_LOG(LogTemp, Log, TEXT("Task Pipe Is Complete? : %s"), TestTask.IsCompleted() ? TEXT("True") : TEXT("False"));
	
	
	// 阻塞直到任务完成并获取结果
	int32 Result = TestTask.GetResult();
	UE_LOG(LogTemp, Log, TEXT("TestTaskResult: %d"), Result);
	// GetResult 已经阻塞
	// TestTask.Wait();

	
	// 多个任务
	TArray<UE::Tasks::FTask> Tasks;
	UE::Tasks::FTaskEvent Event2{ UE_SOURCE_LOCATION };
	
	Tasks.Add(UE::Tasks::Launch(
		UE_SOURCE_LOCATION,
		[&Event2]
		{
			UE_LOG(LogTemp, Log, TEXT("Task 1"));
			// 不让任务在执行体结束时自动标记为已完成，需要手动触发
			AddNested(Event2);
		}
	));
	Tasks.Add(UE::Tasks::Launch(UE_SOURCE_LOCATION, []{ UE_LOG(LogTemp, Log, TEXT("Task 2")); }));

	// 任务依赖，Task 1 和 Task 2 完成后，Task 3 才可执行
	UE::Tasks::TTask<void> Task3 = UE::Tasks::Launch(
		UE_SOURCE_LOCATION,
		[]{ UE_LOG(LogTemp, Log, TEXT("Task 3")); },
		UE::Tasks::Prerequisites(Tasks[0], Tasks[1])
	);
	
	// 等待任意一个任务完成，返回已完成任务的索引
	int32 CompletedTaskIndex = UE::Tasks::WaitAny(Tasks);
	UE_LOG(LogTemp, Log, TEXT("CompletedTaskIndex: %d"), CompletedTaskIndex);

	// 标记 Task 1 为已完成，Task 3 才可执行
	Event2.Trigger();

	// 等待所有任务完成
	UE::Tasks::Wait(Tasks);

	
	// 任务管线
	UE::Tasks::FPipe Pipe{ UE_SOURCE_LOCATION };
	UE::Tasks::FTask TaskPipe = Pipe.Launch(UE_SOURCE_LOCATION, []{ UE_LOG(LogTemp, Log, TEXT("Task Pipe")); });
	UE::Tasks::FTask TaskPipe2 = Pipe.Launch(UE_SOURCE_LOCATION, []{ UE_LOG(LogTemp, Log, TEXT("Task Pipe 2")); });

	// 等待管线完成
	Pipe.WaitUntilEmpty();
	
}

void UEditorUtilityTextRefreshHelper::TestSlateStyle()
{
	auto RoundBoxBrush = FMyTestStyle::Get().GetBrush(FMyTestStyle::GetRoundBoxBrushName());
	auto ImageBrush = FMyTestStyle::Get().GetBrush(FMyTestStyle::GetImageBrushName());

	TSharedRef<SWindow> Window = SNew(SWindow)
	.Title(FText::FromString("Test Window"))
	.SizingRule(ESizingRule::UserSized)
	.ClientSize(FVector2D(1000.f, 700.f))
	.AutoCenter(EAutoCenter::PreferredWorkArea)
	.ScreenPosition(FVector2D(0, 0))
	.IsEnabled(true)
	.SupportsMinimize(true)
	.SupportsMaximize(true);

	Window->SetContent(
		SNew(SOverlay)
		+ SOverlay::Slot()
		[
			SNew(SImage)
			.Image(ImageBrush)
		]
		+ SOverlay::Slot()
		[
			SNew(SImage)
			.Image(RoundBoxBrush)
		]
	);
	
	FSlateApplication::Get().AddWindow(Window);

}

FString UEditorUtilityTextRefreshHelper::TestFunctionPrint()
{
	return GEditorSettingsIni;
}

FString UEditorUtilityTextRefreshHelper::TestLocalization(int32 Params)
{
	FText HoldText = FText::FromStringTable(TEXT("TestGameStringTable"), TEXT("Hold"));
	FText HoldText2 = FText::FromStringTable(TEXT("TestGameStringTable"), TEXT("Hold223"));
	FString t = NSLOCTEXT("TtNS", "Tt", "testtext").ToString();
	FString t2 = NSLOCTEXT("TtNS", "Tt2", "testtext2").ToString();
	UE_LOG(LogTemp, Log, TEXT("HoldText: %s"), *HoldText.ToString());
	UE_LOG(LogTemp, Log, TEXT("Hold2Text: %s"), *HoldText2.ToString());
	UE_LOG(LogMetaDataPlugin, Log, TEXT("tText: %s"), *t);
	UE_LOG(LogMetaDataPlugin, Log, TEXT("t2Text: %s"), *t2);
	return t;
}

// Function to add or update custom metadata on a specified asset
// AssetPath should be the object path, e.g., "/Game/MyFolder/MyBlueprintAsset.MyBlueprintAsset"
// bool UEditorUtilityTextRefreshHelper::AddOrUpdateCustomMetadataToAsset(const FString& AssetPath, const FName& TagKey, const FString& TagValue)
// {
//     if (AssetPath.IsEmpty() || TagKey.IsNone())
//     {
//         UE_LOG(LogTemp, Error, TEXT("AddOrUpdateCustomMetadataToAsset: Invalid AssetPath or TagKey provided."));
//         return false;
//     }
//
//     // 1. Load the asset object
//     // Using StaticLoadObject which is fine for editor utilities.
//     // Ensure the path is the object path, not just the package path.
//     UObject* LoadedAsset = StaticLoadObject(UObject::StaticClass(), nullptr, *AssetPath);
//     if (!LoadedAsset)
//     {
//         UE_LOG(LogTemp, Error, TEXT("AddOrUpdateCustomMetadataToAsset: Failed to load asset at path: %s"), *AssetPath);
//         return false;
//     }
//
//     // 2. Find an existing instance of our metadata object or create a new one
//     UMyCustomAssetMetadata* MetadataObject = nullptr;
//
//     // Check if AssetUserData of our custom type already exists on the asset
//     TArray<UAssetUserData*> ExistingUserDataArray = LoadedAsset->GetAssetUserDataArray();
//     for (UAssetUserData* UserData : ExistingUserDataArray)
//     {
//         if (UserData && UserData->IsA<UMyCustomAssetMetadata>())
//         {
//             MetadataObject = Cast<UMyCustomAssetMetadata>(UserData);
//             break;
//         }
//     }
//
//     // If no existing metadata object of our type was found, create a new one
//     if (!MetadataObject)
//     {
//         // Create the new UMyCustomAssetMetadata object, outer_ed to the loaded asset
//         MetadataObject = NewObject<UMyCustomAssetMetadata>(LoadedAsset, UMyCustomAssetMetadata::StaticClass());
//         if (!MetadataObject)
//         {
//             UE_LOG(LogTemp, Error, TEXT("AddOrUpdateCustomMetadataToAsset: Failed to create UMyCustomAssetMetadata for asset: %s"), *AssetPath);
//             return false;
//         }
//         // Add the new metadata object to the asset's AssetUserData array
//         LoadedAsset->AddAssetUserData(MetadataObject);
//         UE_LOG(LogTemp, Log, TEXT("AddOrUpdateCustomMetadataToAsset: Added new UMyCustomAssetMetadata to asset: %s"), *AssetPath);
//     }
//
//     // 3. Add or update the specific tag in our metadata object's CustomTags map
//     MetadataObject->CustomTags.FindOrAdd(TagKey) = TagValue;
//     UE_LOG(LogTemp, Log, TEXT("AddOrUpdateCustomMetadataToAsset: Set tag '%s' to '%s' on asset: %s"), *TagKey.ToString(), *TagValue, *AssetPath);
//
//     // 4. Mark the asset's package as dirty and save it to persist the changes
//     UPackage* AssetPackage = LoadedAsset->GetOutermost();
//     if (AssetPackage)
//     {
//         // Mark the package as needing to be saved
//         AssetPackage->MarkPackageDirty();
//
//         FString PackageFileName = FPackageName::LongPackageNameToFilename(AssetPackage->GetName(), FPackageName::GetAssetPackageExtension());
//         
//         FSavePackageArgs SaveArgs;
//         SaveArgs.TopLevelFlags = EObjectFlags::RF_Public | EObjectFlags::RF_Standalone;
//         SaveArgs.SaveFlags = SAVE_NoError; // Add other flags like SAVE_Async if needed, though for single operations sync is often fine.
//         SaveArgs.bForceByteSwapping = false;
//         SaveArgs.bWarnOfLongFilename = true;
//
//         // Save the package to disk
//         bool bSaved = UPackage::SavePackage(AssetPackage, LoadedAsset, *PackageFileName, SaveArgs);
//
//         if (bSaved)
//         {
//             UE_LOG(LogTemp, Log, TEXT("AddOrUpdateCustomMetadataToAsset: Successfully saved asset package %s with updated metadata."), *PackageFileName);
//
//             // Optional: Inform the Asset Registry that this asset has been updated.
//             // This can help if you need to query the registry immediately and see the changes.
//             // Often, the save itself is enough for the registry to pick it up during its next scan or via file watchers.
//             FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
//             TArray<FAssetData> AssetDataSet;
//             AssetDataSet.Add(AssetRegistryModule.Get().GetAssetByObjectPath(FSoftObjectPath(AssetPath)));
//             AssetRegistryModule.Get().AssetsUpdatedDuringAssetRegistryScan(AssetDataSet); // A more direct way to signal an update for specific assets
//
//             return true;
//         }
//         else
//         {
//             UE_LOG(LogTemp, Error, TEXT("AddOrUpdateCustomMetadataToAsset: Failed to save package for asset: %s. Check logs for details (e.g. write permissions, source control)."), *PackageFileName);
//         }
//     }
//     else
//     {
//         UE_LOG(LogTemp, Error, TEXT("AddOrUpdateCustomMetadataToAsset: Could not get package for asset: %s"), *AssetPath);
//     }
//
//     return false;
// }
