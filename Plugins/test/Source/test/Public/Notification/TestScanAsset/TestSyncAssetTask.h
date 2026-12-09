// AssetSyncTask.h
#pragma once

#include "CoreMinimal.h"
#include "AssetRegistry/AssetData.h"
#include "Widgets/Notifications/SNotificationList.h"
#include "Widgets/Notifications/SProgressBar.h"

struct FStreamableHandle;
class STestProgressBarNotification;

class FAssetSyncTask : public TSharedFromThis<FAssetSyncTask>
{
public:
	
	FAssetSyncTask(const TArray<FAssetData>& InAssets, int32 InBatchSize = 32)
		: Assets(InAssets)
		, TotalSize(InAssets.Num())
		, BatchSize(InBatchSize)
		, CurrentIndex(0)
	{
	}

	void Start();

private:
	bool Tick(float DeltaTime);
	void Finish();

	TArray<FAssetData> Assets;
	int32 TotalSize;
	int32 BatchSize;
	int32 CurrentIndex;

	TSharedPtr<STestProgressBarNotification> ProgressWidget;
	TSharedPtr<SNotificationItem> ProgressNotification;
	FTSTicker::FDelegateHandle TickHandle;

	void CallBackFromAsyncLoad();
	TSharedPtr<FStreamableHandle> AsyncLoadHandle;
	
};
