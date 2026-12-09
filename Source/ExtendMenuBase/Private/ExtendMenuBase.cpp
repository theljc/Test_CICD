#include "ExtendMenuBase.h"

#include "ContentBrowserModule.h"
#include "ExtendEditorStyle.h"
#include "LevelEditor.h"
#include "Widgets/Input/SInputKeySelector.h"
#include "Widgets/Layout/SConstraintCanvas.h"

#define LOCTEXT_NAMESPACE "FExtendMenuBaseModule"

void FExtendMenuBaseModule::StartupModule()
{
    ExtendMenuByFExtend();
	ExtendContentBrowserByFExtend();
	StyleSample();
}

void FExtendMenuBaseModule::ShutdownModule()
{
    
}

void FExtendMenuBaseModule::StyleSample()
{
	UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar.User");

	FToolMenuSection& Section = Menu->FindOrAddSection(NAME_None);
	Section.AddEntry(FToolMenuEntry::InitToolBarButton(  // 添加一个ToolBar按钮
		"Style Button",
		FToolUIActionChoice(FExecuteAction::CreateRaw(this, &FExtendMenuBaseModule::ExistingMainMenuEntryAction)),
		FText::FromString("Label: Style Buttom"),
		FText::FromString("This is a style button by Style Sample"),
		FSlateIcon(                                  // 使用自己注册的FSlateStyleSet设置Icon样式
			FExtendEditorStyleModule::GetStyleSetName(), "AliceTool"))
	);
}

void FExtendMenuBaseModule::ExtendMenuByFExtend()
{
	// 创建一个 FExtender 对象
	TSharedPtr<FExtender> MainMenuExtender = MakeShareable(new FExtender);

	// 将需要拓展的内容设置到该对象中
	MainMenuExtender->AddMenuExtension(
		"EpicGamesHelp",		// 用于定位的ExtensionHook名称
		EExtensionHook::After,	        // 应添加到的具体位置(该Hook之前还是之后)
		nullptr,			// CommandList我们先暂时缺省
		FMenuExtensionDelegate::CreateRaw(
		this, &FExtendMenuBaseModule::MakeExistingMainMenuEntry)	// 绑定制作按钮的代理函数
	);

	MainMenuExtender->AddMenuBarExtension(
		"Help",		// 用于定位的ExtensionHook名称
		EExtensionHook::After,	        // 应添加到的具体位置(该Hook之前还是之后)
		nullptr,			// CommandList我们先暂时缺省
		FMenuBarExtensionDelegate::CreateRaw(
		this, &FExtendMenuBaseModule::MakeNewMenuBarEntry)	// 绑定制作按钮的代理函数
	);

	FLevelEditorModule& LevelEditorModule = 
	FModuleManager::Get().LoadModuleChecked<FLevelEditorModule>("LevelEditor");

	// 将该对象添加到由 FExtensibilityManager 管理的 Extenders 中
	TSharedPtr<FExtensibilityManager> MenuExtensibilityManager = 
	LevelEditorModule.GetMenuExtensibilityManager();

	MenuExtensibilityManager->AddExtender(MainMenuExtender);
}

void FExtendMenuBaseModule::ExtendContentBrowserByFExtend()
{
	// 新的FContentBrowserModule模块
	FContentBrowserModule& ContentBrowserModule = 
	FModuleManager::Get().LoadModuleChecked<FContentBrowserModule>("ContentBrowser");

	// 通过GetAllAssetContextMenuExtenders获取Extenders
	TArray<FContentBrowserMenuExtender_SelectedPaths>& Extenders = 
	ContentBrowserModule.GetAllAssetContextMenuExtenders();

	// 注意此处添加代理应与Extenders中对应
	Extenders.Add(FContentBrowserMenuExtender_SelectedPaths::CreateRaw(
	this, &FExtendMenuBaseModule::ExtendAssetContextMenu));
}

void FExtendMenuBaseModule::MakeNewMenuBarEntry(FMenuBarBuilder& MenuBarBuilder)
{
	MenuBarBuilder.AddPullDownMenu(						// 添加下拉菜单按钮
		FText::FromString("New Menu"),					// 该按钮名称
		FText::FromString("This is a new menu bar button"),
		FNewMenuDelegate::CreateRaw(this, &FExtendMenuBaseModule::MakeNewMainMenuEntry),
		"New Menu Hook"					                // 该按钮的ExtensionHook
	);
}

void FExtendMenuBaseModule::MakeNewMainMenuEntry(FMenuBuilder& MenuBuilder)
{
	MenuBuilder.BeginSection("Section 1", FText::FromString("Section 1"));	// 设置Section

	MenuBuilder.AddMenuEntry(
		FText::FromString("New Menu Button"),
		FText::FromString("This is a new menu button"),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FExtendMenuBaseModule::ExistingMainMenuEntryAction))
	);

	MenuBuilder.EndSection();
}

TSharedRef<FExtender> FExtendMenuBaseModule::ExtendAssetContextMenu(const TArray<FString>& SelectedPaths)
{
	TSharedRef<FExtender> MenuExtender(new FExtender());

	if(SelectedPaths.Num() > 0)
	{
		MenuExtender->AddMenuExtension(
			"ContentBrowserGetContent",
			EExtensionHook::Before,
			nullptr,
			FMenuExtensionDelegate::CreateRaw(this, &FExtendMenuBaseModule::MakeAssetContextMenuEntry));
	}
	return MenuExtender;
}

void FExtendMenuBaseModule::MakeAssetContextMenuEntry(FMenuBuilder& MenuBuilder)
{
	MenuBuilder.AddMenuEntry(
		FText::FromString("Asset Context Menu Button"),
		FText::FromString("This is a asset context menu button"),
		FSlateIcon(),
		FUIAction(FExecuteAction::CreateRaw(this, &FExtendMenuBaseModule::ExistingMainMenuEntryAction))
	);
}

void FExtendMenuBaseModule::MakeExistingMainMenuEntry(FMenuBuilder& MenuBuilder)
{
	MenuBuilder.AddMenuEntry(
		FText::FromString("Existing Hook Button"),	        // 按钮名称
		FText::FromString("This is a existing hook extend"),	// 按钮提示
		FSlateIcon(),	            // 我们可以为按钮添加图标，这里暂时缺省
		FUIAction(FExecuteAction::CreateRaw(
		this, &FExtendMenuBaseModule::ExistingMainMenuEntryAction))// 绑定执行按钮的代理函数
	);

	MenuBuilder.AddSeparator();
	MenuBuilder.AddSeparator();
	
}

void FExtendMenuBaseModule::ExistingMainMenuEntryAction()
{
	SpawnWindow();
}

void FExtendMenuBaseModule::SpawnWindow()
{
	// 创建新窗口
	TSharedRef<SWindow> Window = SNew(SWindow)
	.Title(FText::FromString("Alice Window"))
	.SizingRule(ESizingRule::UserSized)
	.ClientSize(FVector2D(1000.f, 700.f))
	.AutoCenter(EAutoCenter::PreferredWorkArea)
	.ScreenPosition(FVector2D(0, 0))
	.IsEnabled(true)
	.SupportsMinimize(true)
	.SupportsMaximize(true);
	
	// 设置窗口内容
	Window->SetContent
	(
		SNew(SConstraintCanvas)
		+SConstraintCanvas::Slot()
		.Alignment(0.5f)
		.Anchors(0.5f)
		.Offset(FMargin(0.0f, 0.0f, 300.f, 100.f))
		.AutoSize(true)
		[
			// SNew(STextBlock)
			SNew(SInputKeySelector)
			// .OnKeySelected(this, &FExtendMenuBaseModule::KeySelect) // 处理按键选中的回调
			.AllowModifierKeys(true) // 是否允许组合键
		]
	);

	// 显示新窗口
	FSlateApplication::Get().AddWindow(Window);
}

void FExtendMenuBaseModule::KeySelect(const FInputChord& InDelegate)
{
	UE_LOG(LogTemp, Warning, TEXT("ExistingMainMenuEntryAction is called."))
	
}

#undef LOCTEXT_NAMESPACE
    
IMPLEMENT_MODULE(FExtendMenuBaseModule, ExtendMenuBase)