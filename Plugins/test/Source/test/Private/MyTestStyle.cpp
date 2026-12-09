// Fill out your copyright notice in the Description page of Project Settings.


#include "MyTestStyle.h"
#include "Framework/Application/SlateApplication.h"
#include "Styling/SlateStyleRegistry.h"
#include "Interfaces/IPluginManager.h"

TSharedPtr< FSlateStyleSet > FMyTestStyle::StyleInstance = NULL;
const FVector2D Icon400x400(400.0f, 400.0f);
auto ModuleName = TEXT("test");

void FMyTestStyle::Initialize()
{
	if (!StyleInstance.IsValid())
	{
		StyleInstance = Create();
		AddImageBrush();
		AddRoundBoxBrush();
		FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
	}
}

void FMyTestStyle::Shutdown()
{
	FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
	ensure(StyleInstance.IsUnique());
	StyleInstance.Reset();
}

FName FMyTestStyle::GetStyleSetName()
{
	// 使用静态变量，避免每次调用都构造 FName
	static FName StyleSetName(TEXT("TestStyle"));
	return StyleSetName;
}

void FMyTestStyle::AddImageBrush()
{
	//注册图标：
	StyleInstance->Set(GetImageBrushName(), new FSlateImageBrush(GetPluginResourcesDir() + TEXT("/Picture1.png"), Icon400x400));

}

void FMyTestStyle::AddRoundBoxBrush()
{
	FSlateRoundedBoxBrush* RoundedBoxBrush = new FSlateRoundedBoxBrush(FLinearColor(), FVector4(50.f, 50.f, 50.f, 50.f));
	RoundedBoxBrush->OutlineSettings.Width = 10.f;
	RoundedBoxBrush->OutlineSettings.Color = FLinearColor(1,0,0);

	StyleInstance->Set(GetRoundBoxBrushName(), RoundedBoxBrush);
}

FName FMyTestStyle::GetImageBrushName()
{
	// 使用静态变量，避免每次调用都构造 FName
	static FName BrushName(TEXT("ImageBrush"));
	return BrushName;
}

FName FMyTestStyle::GetRoundBoxBrushName()
{
	// 使用静态变量，避免每次调用都构造 FName
	static FName BrushName(TEXT("RoundBoxBrush"));
	return BrushName;
}

FSlateStyleSet& FMyTestStyle::Get()
{
	check(StyleInstance.IsValid());
	return *StyleInstance;
}

FString FMyTestStyle::GetPluginResourcesDir()
{
	TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(ModuleName);
	if (!Plugin.IsValid())
	{
		UE_LOG(LogTemp, Error, TEXT("FMyTestStyle: 找不到插件 %s，无法设置资源目录"), ModuleName);
	}

	return Plugin->GetBaseDir() / TEXT("Resources");
}

TSharedRef< FSlateStyleSet > FMyTestStyle::Create()
{
	//创建一个新的Style实例：
	TSharedRef< FSlateStyleSet > Style = MakeShareable(new FSlateStyleSet(GetStyleSetName()));

	FString PluginResourcesDir = GetPluginResourcesDir();
	
	//设置资源目录，为本插件的Resources目录
	Style->SetContentRoot(PluginResourcesDir);
	
	return Style;
}

#undef IMAGE_BRUSH


void FMyTestStyle::ReloadTextures()
{
	if (FSlateApplication::IsInitialized())
		FSlateApplication::Get().GetRenderer()->ReloadTextureResources();
}
