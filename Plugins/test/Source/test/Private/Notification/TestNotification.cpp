// Fill out your copyright notice in the Description page of Project Settings.


#include "Notification/TestNotification.h"

#include "Editor.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Notification/TestProgressBarNotification.h"
#include "Widgets/Notifications/SNotificationList.h"


ATestNotification::ATestNotification()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ATestNotification::BeginPlay()
{
	Super::BeginPlay();
	
}

void ATestNotification::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

int32 ATestNotification::GetProgress()
{
	return CurrentProgress;
}

void ATestNotification::AddProgress(int32 NewProgress)
{
	CurrentProgress += NewProgress;
}

void ATestNotification::TestNotification()
{
	CurrentProgress = 0;

	FNotificationInfo Info(FText::FromString(TEXT("InitialText")));
	Info.bFireAndForget = false;
	Info.ExpireDuration = 0.0f;
	Info.ContentWidget = SAssignNew(ProgressBarWidget, STestProgressBarNotification)
		.ProgressText(FText::FromString(TEXT("Generating...")));

	NotificationItem = FSlateNotificationManager::Get().AddNotification(Info);
	if (NotificationItem.IsValid())
	{
		NotificationItem->SetCompletionState(SNotificationItem::CS_Pending);
	}

	if (ProgressBarWidget.IsValid())
	{
		ProgressBarWidget->SetProgressPercent(0.0f);
	}

	GEditor->GetTimerManager()->SetTimer(TimerHandle,
	FTimerDelegate::CreateLambda(
		[this]()
		{
			if (!NotificationItem.IsValid() || !ProgressBarWidget.IsValid())
			{
				GEditor->GetTimerManager()->ClearTimer(TimerHandle);
				return;
			}

			if (GetProgress() >= MaxProgress)
			{
				GEditor->GetTimerManager()->ClearTimer(TimerHandle);

				ProgressBarWidget->SetProgressPercent(100.0f);
				ProgressBarWidget->SetProgressText(FText::FromString(
					FString::Printf(TEXT("Finished\n%d shapes"), GetProgress())));

				NotificationItem->SetCompletionState(SNotificationItem::CS_Success);
				NotificationItem->ExpireAndFadeout();

				UE_LOG(LogTemp, Log, TEXT("Progress Stop"));
			}
			else
			{
				AddProgress(Increment);

				const float Percent = FMath::Clamp(
					(static_cast<float>(GetProgress()) / static_cast<float>(MaxProgress)) * 100.0f,
					0.0f,
					100.0f);

				ProgressBarWidget->SetProgressPercent(Percent);
				ProgressBarWidget->SetProgressText(FText::FromString(
					FString::Printf(TEXT("Generating.\n%d shapes"), GetProgress())));
			}
		}
	),
	1.0f,
	true
	);
}
