// AssetSyncTask.cpp
#include "Notification/TestScanAsset/TestSyncAssetTask.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Widgets/Notifications/SNotificationList.h"
#include "Editor.h"
#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "Notification/TestProgressBarNotification.h"

void FAssetSyncTask::Start()
{
    if (Assets.Num() == 0)
    {
        Finish();
        return;
    }
    
    // 进度条控件
    ProgressWidget = SNew(STestProgressBarNotification).ProgressText(FText::FromString(TEXT("加载进度")));
    
    // 创建进度通知
    FNotificationInfo Info(ProgressWidget);
    Info.bFireAndForget = false;
    Info.bAllowThrottleWhenFrameRateIsLow = false;
    Info.ExpireDuration = 0.0f;
    
    ProgressNotification = FSlateNotificationManager::Get().AddNotification(Info);

    TArray<FSoftObjectPath> LoadedItems;
    for (FAssetData Asset : Assets)
    {
        LoadedItems.AddUnique(Asset.GetSoftObjectPath());
    }
	
    FStreamableManager& Streamable = UAssetManager::Get().GetStreamableManager();;
    AsyncLoadHandle = Streamable.RequestAsyncLoad(
        LoadedItems,
        // 为了传入参数，使用 Lambda 表达式
        FStreamableDelegate::CreateLambda([this]()
        {
            CallBackFromAsyncLoad();
        })
    );
    
    // 绑定 Tick，每帧执行一次
    TickHandle = FTSTicker::GetCoreTicker().AddTicker(
        FTickerDelegate::CreateSP(AsShared(), &FAssetSyncTask::Tick),
        0.0f // 每帧都执行
    );
    
}

bool FAssetSyncTask::Tick(float DeltaTime)
{
    // if (CurrentIndex >= Assets.Num())
    // {
    //     Finish(false);
    //     return false; // 停止 Tick
    // }

    // 处理一批
    // const int32 End = FMath::Min(CurrentIndex + BatchSize, Assets.Num());

    // for (int32 i = CurrentIndex; i < End; ++i)
    // {
    //     UObject* Asset = Assets[i].GetAsset(); // 同步加载单个资产
    //     if (IsValid(Asset))
    //     {
    //         UE_LOG(LogTemp, Log, TEXT("加载资产: %s"), *Asset->GetName())
    //     }
    // }
    // CurrentIndex = End;

    // 更新进度条
    // if (ProgressWidget.IsValid())
    // {
    //     float CurrentPercent = static_cast<float>(CurrentIndex) / static_cast<float>(TotalSize) * 100.f;
    //     ProgressWidget->SetProgressPercent(CurrentPercent);
    //     ProgressWidget->SetProgressText(FText::FromString(
    //                 FString::Printf(TEXT("已处理 %d 个资产"), End)));
    // }

    // if (UKismetMathLibrary::NearlyEqual_FloatFloat(AsyncLoadHandle->GetProgress(), 1.0f))
    // {
    //     ProgressWidget->SetProgressPercent(AsyncLoadHandle->GetProgress());
    //     Finish(false);
    //     return false; // 停止 Tick
    // }

    if (ProgressWidget.IsValid() && AsyncLoadHandle.IsValid())
    {
        ProgressWidget->SetProgressPercent(AsyncLoadHandle->GetProgress());
    }
    
    return true; // 继续 Tick
}

void FAssetSyncTask::Finish()
{
    // 停止 Tick
    if (TickHandle.IsValid())
    {
        FTSTicker::GetCoreTicker().RemoveTicker(TickHandle);
        TickHandle.Reset();
    }

    // 关闭通知
    if (ProgressNotification.IsValid())
    {
        ProgressNotification->ExpireAndFadeout();
        ProgressNotification.Reset();
    }

    ProgressWidget.Reset();

    for (FAssetData& LoadedItem : Assets)
    {
        UObject* Asset = LoadedItem.GetAsset();
        if (IsValid(Asset))
        {
            UE_LOG(LogTemp, Log, TEXT("加载资产: %s"), *Asset->GetName())
        }
    }
    
    UE_LOG(LogTemp, Warning, TEXT("加载完成"))
}

void FAssetSyncTask::CallBackFromAsyncLoad()
{
    ProgressWidget->SetProgressPercent(AsyncLoadHandle->GetProgress());
    Finish();
}
