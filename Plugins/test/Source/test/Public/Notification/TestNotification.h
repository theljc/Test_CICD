// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Widgets/Notifications/SNotificationList.h"
#include "TestNotification.generated.h"

class FAssetSyncTask;
class STestProgressBarNotification;

UCLASS()
class TEST_API ATestNotification : public AActor
{
	GENERATED_BODY()

public:
	ATestNotification();
	
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

public:

	UFUNCTION(BlueprintCallable)
	void TestNotification();
	
	int32 GetProgress();
	void AddProgress(int32 NewProgress);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentProgress = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 MaxProgress = 10;

	int32 Increment = 1;
	FTimerHandle TimerHandle;
	TSharedPtr<SNotificationItem> NotificationItem;
	TSharedPtr<STestProgressBarNotification> ProgressBarWidget;
	
};
