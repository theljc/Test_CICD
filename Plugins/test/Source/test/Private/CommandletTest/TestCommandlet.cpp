// Fill out your copyright notice in the Description page of Project Settings.


#include "test/Public/CommandletTest/TestCommandlet.h"

int32 UTestCommandlet::Main(const FString& Params)
{
	TArray<FString> Tokens;
	TArray<FString> Switches;
	TMap<FString, FString> ParamsMap;
	ParseCommandLine(*Params, Tokens, Switches, ParamsMap);
	for (const auto& Token : Tokens)
	{
		UE_LOG(LogTemp, Warning, TEXT("Token: %s"), *Token);
	}

	return 0;
}
