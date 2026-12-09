// Fill out your copyright notice in the Description page of Project Settings.


#include "MetaDataTest/MyMaterialInstanceConstant.h"

#include "MetaDataTest/MyCustomAssetMetadata.h"
#include "UObject/AssetRegistryTagsContext.h"

void UMyMaterialInstanceConstant::GetAssetRegistryTags(FAssetRegistryTagsContext Context) const
{
	TArray<UTexture*> usedTextures = {};
	GetUsedTextures(usedTextures, EMaterialQualityLevel::Epic, false, ERHIFeatureLevel::SM6, false);
	
	Context.AddTag(FAssetRegistryTag(FName("NumUsedTex"), FString::FromInt(usedTextures.Num()), FAssetRegistryTag::TT_Numerical));

	// for (const TObjectPtr<UAssetUserData>& UserData : AssetUserData)
	// {
	// 	if (const UMyCustomAssetMetadata* Metadata = Cast<UMyCustomAssetMetadata>(UserData.Get()))
	// 	{
	// 		// Metadata->AppendAssetRegistryTags(Context);
	// 		for (auto& i : Metadata->CustomTags)
	// 		{
	// 			Context.AddTag(FAssetRegistryTag(i.Key, i.Value, FAssetRegistryTag::TT_Alphabetical));
	// 		}
	// 	}
	// }
	
	Super::GetAssetRegistryTags(Context);
}
