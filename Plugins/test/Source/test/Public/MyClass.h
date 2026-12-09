// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyClass.generated.h"

struct FStreamableHandle;

UCLASS()
class TEST_API AMyClass : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMyClass();

//测试本地化
	/**
	 * Prints a string to the log, and optionally, to the screen
	 * If Print To Log is true, it will be visible in the Output Log window.  Otherwise it will be logged only as 'Verbose', so it generally won't show up.
	 *
	 * @param	InString		The string to log out
	 * @param	bPrintToScreen	Whether or not to print the output to the screen
	 * @param	bPrintToLog		Whether or not to print the output to the log
	 * @param	bPrintToConsole	Whether or not to print the output to the console
	 * @param	TextColor		The color of the text to display
	 * @param	Duration		The display duration (if Print to Screen is True). Using negative number will result in loading the duration time from the config.
	 * @param	Key				If a non-empty key is provided, the message will replace any existing on-screen messages with the same key.
	 */
	UFUNCTION(BlueprintCallable, meta=(DisplayName="Print 123 String", WorldContext="WorldContextObject", CallableWithoutWorldContext, Keywords = "log print", AdvancedDisplay = "2", DevelopmentOnly), Category="Development")
	static void Print123String(const UObject* WorldContextObject, const FString& InString = FString(TEXT("Hello")), bool bPrintToScreen = true, bool bPrintToLog = true, FLinearColor TextColor = FLinearColor(0.0f, 0.66f, 1.0f), float Duration = 2.f, const FName Key = NAME_None);

// 异步加载
	UFUNCTION(BlueprintCallable)
	void TestAsyncLoad(FVector LocationToSpawn);

	// 异步加载完成后的回调
	void CallBackFromAsyncLoad(const FVector& LocationToSpawn);

	// 异步加载的句柄
	TSharedPtr<FStreamableHandle> AsyncLoadHandle;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Items")
	TArray<TSoftClassPtr<AActor>> ItemList_AsyncLoad;

	TArray<FSoftObjectPath> LoadedItems;
// end 异步加载

// 控制台变量 CVarTestIntConsole 改变时调用
	void TestPrintConfig(int32 TestInt);
// end 控制台变量

// 序列化
	class FMyClass // 测试类
	{
	public:
		int64 intaaa = 0;
		FString Name = "";
		TArray<float> Array;

		/** CombatRecorderInfo serialization */
		friend FArchive& operator<<( FArchive& Ar, FMyClass& D )
		{
			Ar << D.intaaa;
			Ar << D.Name;
			Ar << D.Array;
			return Ar;
		}
	};
	
	UFUNCTION(BlueprintCallable)
	void TestSerializeClass();

	UFUNCTION(BlueprintCallable)
	void TestLoadClass();
// end 序列化

// 慢任务显示进度
	UFUNCTION(BlueprintCallable)
	void DoSlowWork(int32 SpawnNum, int32 BatchSize);
// end 慢任务显示进度
	
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
