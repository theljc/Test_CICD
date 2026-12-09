#include "ExtendEditorStyle.h"

#include "Styling/SlateStyleRegistry.h"

#define LOCTEXT_NAMESPACE "FExtendEditorStyleModule"

void FExtendEditorStyleModule::StartupModule()
{
    Initialize();
}

void FExtendEditorStyleModule::ShutdownModule()
{
	FSlateStyleRegistry::UnRegisterSlateStyle(*StyleSet);
	StyleSet.Reset();
}

FName FExtendEditorStyleModule::GetStyleSetName()
{
	return StyleSetName;
}

void FExtendEditorStyleModule::Initialize()
{
	if(!StyleSet.IsValid())
	{
		StyleSet = CreateSlateStyleSet();
		FSlateStyleRegistry::RegisterSlateStyle(*StyleSet);
	}
}

TSharedRef<FSlateStyleSet> FExtendEditorStyleModule::CreateSlateStyleSet()
{
	TSharedRef<FSlateStyleSet> SlateStyleSet = MakeShareable(new FSlateStyleSet(StyleSetName));

	const FString RootPath = FPaths::ProjectDir() + TEXT("/Resource/");
	SlateStyleSet->SetContentRoot(RootPath);
	
	// 添加Style
	{
		const FVector2D IconeSize(16.f, 16.f);
		FSlateImageBrush* SlateImageBrush = 
		new FSlateImageBrush(RootPath + TEXT("RGB.jpg"), IconeSize);

		SlateStyleSet->Set("AliceTool", SlateImageBrush);
	}
	
	return SlateStyleSet;
}

#undef LOCTEXT_NAMESPACE
    
IMPLEMENT_MODULE(FExtendEditorStyleModule, ExtendEditorStyle)