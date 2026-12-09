// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "UObject/AssetRegistryTagsContext.h"
#include "MyProperty_AssetRegistrySearchable.generated.h"

/**
 * 
 */
UCLASS()
class TEST_API UMyProperty_AssetRegistrySearchable : public UDataAsset
{
	GENERATED_BODY()
public:
	// 标记 AssetRegistrySearchable 后，可以被 AssetRegistry 搜索
	UPROPERTY(EditAnywhere, BlueprintReadWrite, AssetRegistrySearchable, Category
	= DataRegistry)
	FString MyIdForSearch;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 OtherValue = 123;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = DataRegistry)
	FString MyOtherIdForSearch;
public:
	virtual void GetAssetRegistryTags(FAssetRegistryTagsContext Context) const
	override
	{
		//called on CDO and instances
		Super::GetAssetRegistryTags(Context);
		Context.AddTag(FAssetRegistryTag(TEXT("MyOtherId"),MyOtherIdForSearch,
		UObject::FAssetRegistryTag::TT_Alphabetical));
	}
	
};
