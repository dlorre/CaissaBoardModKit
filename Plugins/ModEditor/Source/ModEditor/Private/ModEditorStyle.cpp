// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#include "ModEditorStyle.h"
#include "Styling/SlateStyleRegistry.h"
#include "Framework/Application/SlateApplication.h"
#include "Slate/SlateGameResources.h"
#include "Interfaces/IPluginManager.h"
#include "Styling/SlateStyleMacros.h"

#define RootToContentDir Style->RootToContentDir

TSharedPtr<FSlateStyleSet> FModEditorStyle::StyleInstance = nullptr;

void FModEditorStyle::Initialize()
{
	if (!StyleInstance.IsValid())
	{
		StyleInstance = Create();
		FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
	}
}

void FModEditorStyle::Shutdown()
{
	FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
	ensure(StyleInstance.IsUnique());
	StyleInstance.Reset();
}

FName FModEditorStyle::GetStyleSetName()
{
	static FName StyleSetName(TEXT("ModEditorStyle"));
	return StyleSetName;
}

const FVector2D Icon16x16(16.0f, 16.0f);
const FVector2D Icon20x20(20.0f, 20.0f);

TSharedRef< FSlateStyleSet > FModEditorStyle::Create()
{
	TSharedRef< FSlateStyleSet > Style = MakeShareable(new FSlateStyleSet("ModEditorStyle"));
	FString contentRoot = IPluginManager::Get().FindPlugin("ModEditor")->GetBaseDir() / TEXT("Resources");
	UE_LOG(LogTemp, Display, TEXT("content root %s"), *contentRoot);
	Style->SetContentRoot(IPluginManager::Get().FindPlugin("ModEditor")->GetBaseDir() / TEXT("Resources"));

	Style->Set("ModEditor.CreateModWindow", new IMAGE_BRUSH_SVG(TEXT("CreateModIcon"), Icon20x20));
	Style->Set("ModEditor.PackageModAction", new IMAGE_BRUSH_SVG(TEXT("BoxIcon"), Icon20x20));

	return Style;
}

void FModEditorStyle::ReloadTextures()
{
	if (FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().GetRenderer()->ReloadTextureResources();
	}
}

const ISlateStyle& FModEditorStyle::Get()
{
	return *StyleInstance;
}
