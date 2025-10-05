// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#include "ModEditor.h"

#include "CoreMinimal.h"
#include "EditorUtilityWidgetBlueprint.h"
#include "EditorUtilitySubsystem.h"

#include "AssetToolsModule.h"

#include "ModCreator.h"
#include "ModPackager.h"
#include "ModEditorStyle.h"
#include "ModEditorCommands.h"
#include "LevelEditor.h"
#include "Widgets/Docking/SDockTab.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Text/STextBlock.h"
#include "ToolMenus.h"


static const FName ModEditorTabName("ModEditor");

#define LOCTEXT_NAMESPACE "FModEditorModule"

FModEditorModule::FModEditorModule()
{
}

void FModEditorModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module

	ModCreator = MakeShared<FModCreator>();
	ModPackager = MakeShared<FModPackager>();

	FModEditorStyle::Initialize();
	FModEditorStyle::ReloadTextures();

	FModEditorCommands::Register();

	PluginCommands = MakeShareable(new FUICommandList);

	PluginCommands->MapAction(
		FModEditorCommands::Get().CreateModWindow,
		FExecuteAction::CreateRaw(this, &FModEditorModule::PluginButtonClicked),
		FCanExecuteAction());

	PluginCommands->MapAction(
		FModEditorCommands::Get().PackageModAction,
		FExecuteAction::CreateRaw(this, &FModEditorModule::PluginButtonClicked),
		FCanExecuteAction());

	UToolMenus::RegisterStartupCallback(
		FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FModEditorModule::RegisterMenus));
}

void FModEditorModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.

	UToolMenus::UnRegisterStartupCallback(this);

	UToolMenus::UnregisterOwner(this);

	FModEditorStyle::Shutdown();

	FModEditorCommands::Unregister();
}


void FModEditorModule::PluginButtonClicked()
{
	if (ModCreator.IsValid())
	{
		ModCreator->CreateMod();
	}
}



void FModEditorModule::RegisterMenus()
{
	// Owner will be used for cleanup in call to UToolMenus::UnregisterOwner
	FToolMenuOwnerScoped OwnerScoped(this);

	FModPackager* Packager = ModPackager.Get();

	{
		UToolMenu* WindowMenu = UToolMenus::Get()->ExtendMenu("MainFrame.MainMenu.Window");
		{
			FToolMenuSection& Section = WindowMenu->FindOrAddSection("CreateContent");

			// Add "Create Mod" entry
			Section.AddMenuEntryWithCommandList(FModEditorCommands::Get().CreateModWindow, PluginCommands);

			// Add "Package Mod" sub-menu directly
			Section.AddSubMenu(
				"PackageModMenu", // A unique name for this sub-menu
				LOCTEXT("PackageModMenu_Label", "Package Mod"),
				LOCTEXT("PackageModMenu_Tooltip", "Share and distribute Mod"),
				FNewMenuDelegate::CreateRaw(Packager, &FModPackager::GeneratePackagerMenuContent),
				false,
				FSlateIcon(FModEditorStyle::GetStyleSetName(), "ModEditor.PackageModAction")
			);
		}
	}

	{
		UToolMenu* PlayToolBarMenu = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar.PlayToolBar");
		{
			FToolMenuSection& Section = PlayToolBarMenu->FindOrAddSection("Play");
			{
				FToolMenuEntry& Entry = Section.AddEntry(
					FToolMenuEntry::InitToolBarButton(FModEditorCommands::Get().CreateModWindow));
				Entry.SetCommandList(PluginCommands);


				FToolMenuEntry& ComboButtonEntry = Section.AddEntry(FToolMenuEntry::InitComboButton(
					"PackageModCombo", // A unique name for this menu entry
					FUIAction(),
					FOnGetContent::CreateSP(Packager, &FModPackager::GeneratePackagerComboButtonContent),
					LOCTEXT("PackageMod_Label", "Package Mod"),
					LOCTEXT("PackageMod_Tooltip", "Share and distribute Mod"),
					FSlateIcon(FModEditorStyle::GetStyleSetName(), "ModEditor.PackageModAction")
				));
				ComboButtonEntry.SetCommandList(PluginCommands);
			}
		}

		UToolMenu* DirectoryMenu = UToolMenus::Get()->ExtendMenu("ContentBrowser.AddNewContextMenu");
		{
			{
				FToolMenuSection& Section = DirectoryMenu->FindOrAddSection(
					FName(TEXT("CaissaBoard")), FText::FromString(TEXT("Caïssa Board")),
					FToolMenuInsert(NAME_None, EToolMenuInsertType::First));
				Section.AddMenuEntry(
					"Create2DBoard",
					LOCTEXT("Create2DBoard", "Create 2D Board..."),
					LOCTEXT("Create2DBoard_NewAsset", "Add a 2D board to this folder."),
					FSlateIcon(FAppStyle::GetAppStyleSetName(), "Icons.Plus"),
					FUIAction(
						FExecuteAction::CreateRaw(ModCreator.Get(), &FModCreator::Add2DBoard)
					)
				).InsertPosition = FToolMenuInsert(NAME_None, EToolMenuInsertType::First);
				Section.AddMenuEntry(
					"Create2DPieces",
					LOCTEXT("Create2DPieces", "Create 2D Pieces..."),
					LOCTEXT("Create2DPieces_NewAsset", "Add a set of 2D pieces to this folder."),
					FSlateIcon(FAppStyle::GetAppStyleSetName(), "Icons.Plus"),
					FUIAction(
						FExecuteAction::CreateRaw(ModCreator.Get(), &FModCreator::Add2DPieces)
					)
				).InsertPosition = FToolMenuInsert(NAME_None, EToolMenuInsertType::First);
				Section.AddMenuEntry(
					"Create3DBoard",
					LOCTEXT("Create3DBoard", "Create 3D Board..."),
					LOCTEXT("Create3DBoard_NewAsset", "Add a 3D board to this folder."),
					FSlateIcon(FAppStyle::GetAppStyleSetName(), "Icons.Plus"),
					FUIAction(
						FExecuteAction::CreateRaw(ModCreator.Get(), &FModCreator::Add3DBoard)
					)
				).InsertPosition = FToolMenuInsert(NAME_None, EToolMenuInsertType::First);
				Section.AddMenuEntry(
					"Create3DPieces",
					LOCTEXT("Create3DPieces", "Create 3D Pieces..."),
					LOCTEXT("Create3DPieces_NewAsset", "Add a set of 3D pieces to this folder."),
					FSlateIcon(FAppStyle::GetAppStyleSetName(), "Icons.Plus"),
					FUIAction(
						FExecuteAction::CreateRaw(ModCreator.Get(), &FModCreator::Add3DPieces)
					)
				).InsertPosition = FToolMenuInsert(NAME_None, EToolMenuInsertType::First);
			}
		}
	}
}


#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FModEditorModule, ModEditor)
