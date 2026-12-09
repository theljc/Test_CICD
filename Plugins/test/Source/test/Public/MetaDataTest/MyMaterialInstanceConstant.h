// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Materials/MaterialInstanceConstant.h"
#include "MyMaterialInstanceConstant.generated.h"

/**
 * 
 */
UCLASS()
class TEST_API UMyMaterialInstanceConstant : public UMaterialInstanceConstant
{
	GENERATED_BODY()

public:
#if WITH_EDITOR
	virtual void GetAssetRegistryTags(FAssetRegistryTagsContext Context) const override;
#endif
	
};
