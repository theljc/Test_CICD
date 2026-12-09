// Fill out your copyright notice in the Description page of Project Settings.

#include "ExtendEditorCommand.h"

#include "Framework/Commands/UICommandList.h"
#include "Framework/Docking/TabManager.h"
#include "Widgets/Docking/SDockTab.h"

#define LOCTEXT_NAMESPACE "FExtendEditorCommandModule"


void FExtendEditorCommandModule::StartupModule()
{

}

void FExtendEditorCommandModule::ShutdownModule()
{

}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FExtendEditorCommandModule, ExtendEditorCommand)
