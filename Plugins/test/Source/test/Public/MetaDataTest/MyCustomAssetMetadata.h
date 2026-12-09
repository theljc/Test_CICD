// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/AssetUserData.h"
#include "MyCustomAssetMetadata.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, EditInlineNew)
class TEST_API UMyCustomAssetMetadata : public UAssetUserData
{
	GENERATED_BODY()

public:
	// This map will store our custom key-value pairs.
	// Mark it UPROPERTY so it gets serialized and is accessible.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Custom Metadata")
	TMap<FName, FString> CustomTags;

	void AppendAssetRegistryTags(FAssetRegistryTagsContext Context) const;

	UFUNCTION(BlueprintCallable, Category = "MyAssetUserData")
	static UMyCustomAssetMetadata* GetMyCustomAssetUserData(UObject* Object) {
		//Grab the User Data from the Object
		if (IInterface_AssetUserData* AssetUserData = Cast<IInterface_AssetUserData>(Object))
			return Cast<UMyCustomAssetMetadata>(AssetUserData->GetAssetUserDataOfClass(UMyCustomAssetMetadata::StaticClass()));

		return nullptr;
	}
	
	// Override to provide these tags to the Asset Registry
	// virtual void GetAssetRegistryTags(FAssetRegistryTagsContext Context) const override;

// #if WITH_EDITORONLY_DATA
// 	// Optional: Also provide tags to be displayed in the asset audit window or other editor UIs
// 	// This ensures your custom tags are visible in places like the Reference Viewer or Size Map.
// 	virtual void GetAssetRegistryTagsForEditor(FAssetRegistryTagsContext Context) const;
// #endif
	
};
