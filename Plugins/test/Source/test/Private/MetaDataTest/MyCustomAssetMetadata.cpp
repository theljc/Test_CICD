// Fill out your copyright notice in the Description page of Project Settings.


#include "MetaDataTest/MyCustomAssetMetadata.h"

#include "UObject/AssetRegistryTagsContext.h"

// void UMyCustomAssetMetadata::GetAssetRegistryTags(FAssetRegistryTagsContext Context) const
// {
// 	for (const auto& TagPair : CustomTags)
// 	{
// 		// Add each tag from our map.
// 		// FAssetRegistryTag::TT_Alphabetical is common for string values.
// 		// Other types include TT_Numerical, TT_Chronological, TT_Dimensional.
// 		Context.AddTag(FAssetRegistryTag(TagPair.Key, TagPair.Value, FAssetRegistryTag::TT_Alphabetical));
// 	}
// 	
// 	Super::GetAssetRegistryTags(Context); // Important to call the parent implementation
// }

// #if WITH_EDITORONLY_DATA
// void UMyCustomAssetMetadata::GetAssetRegistryTagsForEditor(FAssetRegistryTagsContext Context) const
// {
// 	// By default, AssetUserData tags might not be shown in some editor views (like Asset Audit)
// 	// unless also added here or if the UAssetUserData itself is marked to expose tags to editor.
// 	// Calling the same logic ensures they are visible.
// 	GetAssetRegistryTags(Context); 
// 	// Alternatively, you could call Super::GetAssetRegistryTagsForEditor(OutTags);
// 	// if UAssetUserData had its own editor-specific tags you wanted to include.
// }
// #endif
void UMyCustomAssetMetadata::AppendAssetRegistryTags(FAssetRegistryTagsContext Context) const
{
	for (const auto& TagPair : CustomTags)
	{
		Context.AddTag(FAssetRegistryTag(TagPair.Key, FString::FromInt(1), FAssetRegistryTag::TT_Numerical));
	}
}
