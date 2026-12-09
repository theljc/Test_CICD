#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FExtendMenuBaseModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
	
private:
	/** Style示例入口 */
	void StyleSample();

	
    /** FExtend拓展方式入口函数 */
    void ExtendMenuByFExtend();
	void ExtendContentBrowserByFExtend();

	/** 在已有拓展点生成一个菜单按钮 */
	void MakeExistingMainMenuEntry(FMenuBuilder& MenuBuilder);
	
	/** 生成一个MenuBar菜单按钮 */
	void MakeNewMenuBarEntry(FMenuBarBuilder& MenuBarBuilder);
	void MakeNewMainMenuEntry(FMenuBuilder& MenuBuilder);

	/** 拓展资产面板上下文菜单 */
	TSharedRef<FExtender> ExtendAssetContextMenu(const TArray<FString>& SelectedPaths);
	/** 生成一个资产面板上下文菜单按钮 */
	void MakeAssetContextMenuEntry(FMenuBuilder& MenuBuilder);
	
	/** 在已有拓展点生成菜单按钮的调用事件 */
	void ExistingMainMenuEntryAction();

	void SpawnWindow();
	void KeySelect( const FInputChord& InDelegate);
	// FOnKeySelected OnKeySelectedDelegate;
};
