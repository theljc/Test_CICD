// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "TestSettings.generated.h"

/**
 * 
 */
UCLASS(config = Game, defaultconfig, meta = (DisplayName = "Test Settings"))
class TEST_API UTestSettings : public UDeveloperSettings
{
	GENERATED_BODY()
public:
	// 项目设置中显示的文件夹选取器
	UPROPERTY(config, EditAnywhere, Category = "Paths",
		meta = (ContentDir, DisplayName = "Save Directory"))
	FDirectoryPath SaveDirectory;

	// 也可以添加一个普通的文件路径选取器（不限制在Content目录）
	UPROPERTY(config, EditAnywhere, BlueprintReadOnly, Category = "Paths",
		meta = (FilePathFilter = "uasset", DisplayName = "Asset File"))
	FFilePath AssetFilePath;

	UPROPERTY(EditAnywhere, Category = "Paths", meta = (ConfigRestartRequired = true))
	bool bRestartRequired;
	
	virtual FName GetCategoryName() const override { return FName("MyCustomCategory"); }
	virtual FText GetSectionText() const override { return NSLOCTEXT("TestSettingNS", "TestSettingsText", "Test Settings Category"); }
	
};
