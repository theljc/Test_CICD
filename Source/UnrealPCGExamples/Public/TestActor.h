// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TestActor.generated.h"

USTRUCT()
struct FMyStruct
{
	GENERATED_BODY()

	UPROPERTY(config, EditAnywhere)
	TMap<FName, uint32> MyMap;
};

UCLASS(config = Game, defaultconfig)
class UNREALPCGEXAMPLES_API ATestActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATestActor();

	UFUNCTION(BlueprintCallable)
	void SaveTestConfigName();

	UFUNCTION(BlueprintCallable)
	FName GetTestConfigName() const
	{
		return TestConfigName;
	}

	UPROPERTY(config, EditAnywhere)
	FName TestConfigName;

	UPROPERTY(config, EditAnywhere)
	TArray<FName> TestConfigName2;

	UPROPERTY(config, EditAnywhere)
	TSet<FName> TestConfigName3;

	UPROPERTY(Config, EditAnywhere)
	FSoftObjectPath TestConfigName4;
	
	UPROPERTY(config, EditAnywhere)
	TSoftObjectPtr<UObject> TestConfigName5;

	UPROPERTY(config, EditAnywhere)
	TSubclassOf<UObject> TestConfigName6;

	UPROPERTY(config, EditAnywhere)
	TMap<FName, FMyStruct> TestConfigName7;
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
