// Fill out your copyright notice in the Description page of Project Settings.


#include "MyClass.h"

#include "Engine/AssetManager.h"
#include "Engine/StreamableManager.h"
#include "Serialization/BufferArchive.h"

static TAutoConsoleVariable<int32> CVarTestIntConsole(
	TEXT("custom.TestInt"),
	123,
	TEXT("测试控制台变量TestInt"));

// Sets default values
AMyClass::AMyClass()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void AMyClass::Print123String(const UObject* WorldContextObject, const FString& InString, bool bPrintToScreen,
	bool bPrintToLog, FLinearColor TextColor, float Duration, const FName Key)
{
	return;
}

// 异步加载
void AMyClass::TestAsyncLoad(FVector LocationToSpawn)
{
	LoadedItems.Empty();
	for (TSoftClassPtr<AActor> SoftClassPtr : ItemList_AsyncLoad)
	{
		LoadedItems.Add(SoftClassPtr.ToSoftObjectPath());
	}
	
	FStreamableManager& Streamable = UAssetManager::Get().GetStreamableManager();;
	AsyncLoadHandle = Streamable.RequestAsyncLoad(
		LoadedItems,
		// 为了传入参数，使用 Lambda 表达式
		FStreamableDelegate::CreateLambda([this, LocationToSpawn]()
		{
			CallBackFromAsyncLoad(LocationToSpawn);
		})
	);
	
}

void AMyClass::CallBackFromAsyncLoad(const FVector& LocationToSpawn)
{
	for (const TSoftClassPtr<AActor>& SoftClass : ItemList_AsyncLoad)
	{
		UClass* ActorClass = SoftClass.Get();
		if (!ActorClass)
		{
			UE_LOG(LogTemp, Warning, TEXT("加载失败: %s"), *SoftClass.ToString());
			continue;
		}
		
		if (GetWorld())
		{
			FActorSpawnParameters Params;
			Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			AActor* Spawned = GetWorld()->SpawnActor<AActor>(
				ActorClass,
				LocationToSpawn,
				FRotator::ZeroRotator,
				Params
			);
		}
		
	}
	
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("结束异步加载"));
}
// end 异步加载

void AMyClass::TestPrintConfig(int32 TestInt)
{
	UE_LOG(LogTemp, Warning, TEXT("%s%d"), TEXT("测试控制台变量TestInt，值："), TestInt);
}

void AMyClass::TestSerializeClass()
{
	FMyClass MyClass;
	MyClass.intaaa =8;
	MyClass.Name = TEXT("asdasda");
	MyClass.Array = {1, 2, 3, 4, 5};

	FBufferArchive BufferArchive;
	BufferArchive << MyClass;
	// 将二进制数据写入文件
	FFileHelper::SaveArrayToFile(BufferArchive, *FPaths::Combine(FPaths::ProjectDir(), TEXT("FMyClass.bin")));
}

void AMyClass::TestLoadClass()
{
	FMyClass MyClass;
	TArray<uint8> BinaryData;
	FFileHelper::LoadFileToArray(BinaryData, *FPaths::Combine(FPaths::ProjectDir(), TEXT("FMyClass.bin")));

	FMemoryReader BinaryReader(BinaryData, false);

	// Deserialize the map
	BinaryReader << MyClass;
	UE_LOG(LogTemp, Warning, TEXT("%s%d"), TEXT("MyClass.intaaa: "), MyClass.intaaa);
	UE_LOG(LogTemp, Warning, TEXT("%s%s"), TEXT("MyClass.Name: "), *MyClass.Name);
}

void AMyClass::DoSlowWork(int32 SpawnNum, int32 BatchSize)
{
	if (BatchSize <= 0 || SpawnNum <= 0) return;
	
	FScopedSlowTask Progress(SpawnNum, NSLOCTEXT("Test", "DoingSlowWork", "开始处理"));
	Progress.MakeDialog();

	UWorld* World = this->GetWorld();
	
	for (int i = 0; i < SpawnNum; i++)
	{
		World->SpawnActor<AActor>();
		
		if (i % BatchSize == 0 || i == SpawnNum - 1)
		{
			Progress.EnterProgressFrame(BatchSize, FText::FromString(FString::Printf(TEXT("生成中 %d/%d"), i+1, SpawnNum)));
		}
	}
}

// Called when the game starts or when spawned
void AMyClass::BeginPlay()
{
	Super::BeginPlay();

	// 获取控制台变量对象
	IConsoleVariable* CVar = CVarTestIntConsole.AsVariable();
	if (CVar)
	{
		// 绑定变化回调
		CVar->OnChangedDelegate().AddLambda([this](IConsoleVariable* Var)
		{
			int32 bNowEnabled = Var->GetInt();
			TestPrintConfig(bNowEnabled);
		});
	}
	
}

// Called every frame
void AMyClass::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

