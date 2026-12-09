// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "EditorUtilityTextRefreshHelper.generated.h"

/**
 * Helper library for refreshing localized text in Editor Utility Widgets
 */
UCLASS()
class UNREALPCGEXAMPLES_API UEditorUtilityTextRefreshHelper : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"))
	static void TestNode_Internal();
	
	UFUNCTION(BlueprintCallable)
	static TArray<UObject*> TestPrint(bool bRecursive);

	UFUNCTION(BlueprintCallable)
	static void TestMetaData(UObject* obj);
	
	UFUNCTION(BlueprintCallable)
	static void AddCustomTag(UObject* Asset);

	UFUNCTION(BlueprintCallable)
	static void TestTaskGraph();

	UFUNCTION(BlueprintCallable)
	static void TestTaskSystem();

	UFUNCTION(BlueprintCallable)
	static void TestSlateStyle();

	UFUNCTION(BlueprintCallable)
	static FString TestFunctionPrint();
	
	/*
	 * function comment
	 * 
	 * @param	IntParam	TestParam
	 * 
	 */
	UFUNCTION(BlueprintCallable, meta=(DisplayName="Test Localization"))
	static FString TestLocalization(int32 IntParam);
	
	// UFUNCTION(BlueprintCallable)
	// static bool AddOrUpdateCustomMetadataToAsset(const FString& AssetPath, const FName& TagKey, const FString& TagValue);
	
};
