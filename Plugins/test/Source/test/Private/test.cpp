// Copyright Epic Games, Inc. All Rights Reserved.

#include "test.h"

#include "MyTestStyle.h"
#include "TestCommands.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/IAssetRegistry.h"
#include "Internationalization/StringTableRegistry.h"
#include "UObject/AssetRegistryTagsContext.h"

#define LOCTEXT_NAMESPACE "FtestModule"

void FtestModule::StartupModule()
{
	FTestCommands::Register();
	FMyTestStyle::Initialize();

	IConsoleManager::Get().RegisterConsoleCommand(
		TEXT("MyPlugin.DisableDebug"),
		TEXT("Disable MyPlugin UE_LOG and PrintString."),
		FConsoleCommandDelegate::CreateRaw(this, &FtestModule::DisableMyPluginDebug),
		ECVF_Default
	);

	FString PluginDir = FPaths::ProjectPluginsDir();
	
	// FStringTableRegistry::Get().Internal_LocTableFromFile(
	// 	TEXT("TestGameStringTable"),
	// 	TEXT("TestGameNamespace"),
	// 	FPaths::Combine(PluginDir, TEXT("test/Content/Localization/TestGame.csv")),
	// 	PluginDir);
	
	// LOCTABLE_FROMFILE_GAME("TestGameStringTable", "TestGameNamespace", "Localization/TestGame.csv");
	LOCTABLE_FROMFILE_GAME("TestGameStringTable", "TestGameNamespace", "../Plugins/test/Content/Localization/TestGame.csv");
	
	// IAssetRegistry& AssetRegistry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry").Get();
	// OnGetExtraObjectTagsHandle = UObject::FAssetRegistryTag::OnGetExtraObjectTagsWithContext.AddRaw(this, &FtestModule::TestAdd);
}

void FtestModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	FTestCommands::Unregister();
	FMyTestStyle::Shutdown();
	IConsoleManager::Get().UnregisterConsoleObject(TEXT("MyPlugin.DisableDebug"));
	// UObject::FAssetRegistryTag::OnGetExtraObjectTagsWithContext.Remove(OnGetExtraObjectTagsHandle);
	
}

void FtestModule::DisableMyPluginDebug()
{
	// 1. 关闭插件日志分类
	
	if (GEngine)
	{
		GEngine->Exec(GEditor->GetWorld(), TEXT("log LogMetaDataPlugin off"));
	}

	// 2. 关闭 PrintString 总开关
	// UMyPluginDebugSettings::bEnablePrintString = false;
}

// void FtestModule::TestAdd(FAssetRegistryTagsContext Context)
// {
// 	Context.AddTag(UObject::FAssetRegistryTag(FName("TestTag"), FString::FromInt(123), UObject::FAssetRegistryTag::TT_Numerical));
// }


#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FtestModule, test)