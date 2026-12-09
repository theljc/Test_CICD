// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"

#include "TestViewModel.generated.h"

/**
 * 未使用
 */
UCLASS()
class TEST_API UTestViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite, FieldNotify, Setter=SetMyProperty, Getter=GetMyProperty)
	bool bTest = false;

	void SetMyProperty(bool bNewValue) { UE_MVVM_SET_PROPERTY_VALUE(bTest, bNewValue); }

	bool GetMyProperty() const { return bTest; };
};
