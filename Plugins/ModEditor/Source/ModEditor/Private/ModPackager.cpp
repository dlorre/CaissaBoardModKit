#include "ModPackager.h"

#include "ModEditorCommands.h"
#include "ModEditorStyle.h"
#include "ModPakSubsystem.h"

#include "HAL/FileManager.h"
#include "HAL/PlatformFilemanager.h"
#include "HAL/PlatformProcess.h"
#include "Misc/Paths.h"

#include "Developer/DesktopPlatform/Public/DesktopPlatformModule.h"
#include "Editor/UATHelper/Public/IUATHelperModule.h"
#include "Editor/MainFrame/Public/Interfaces/IMainFrameModule.h"

#include "FileHelpers.h"


#include "Serialization/CompactBinaryWriter.h"

#define LOCTEXT_NAMESPACE "ModPackager"

FModPackager::FModPackager()
{
}

FModPackager::~FModPackager()
{
}

void FModPackager::OpenModPackager(FString modName)
{
	UE_LOG(LogTemp, Display, TEXT("mod name=%s"), *modName);
	IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();

	FString DefaultDirectory = FPaths::ConvertRelativePathToFull(modName);
	FString OutputDirectory;

	// Prompt the user to save all dirty packages. We'll ensure that if any packages from the mod that the user wants to
	// package are dirty that they will not be able to save them.

	if (!IsAllContentSaved(modName))
	{
		FEditorFileUtils::SaveDirtyPackages(true, true, true);
	}

	if (IsAllContentSaved(modName))
	{
		void* ParentWindowWindowHandle = nullptr;
		IMainFrameModule& MainFrameModule = FModuleManager::LoadModuleChecked<IMainFrameModule>(TEXT("MainFrame"));
		const TSharedPtr<SWindow>& MainFrameParentWindow = MainFrameModule.GetParentWindow();
		if (MainFrameParentWindow.IsValid() && MainFrameParentWindow->GetNativeWindow().IsValid())
		{
			ParentWindowWindowHandle = MainFrameParentWindow->GetNativeWindow()->GetOSWindowHandle();
		}

		PackageMod(modName, OutputDirectory);
		//if (DesktopPlatform->OpenDirectoryDialog(ParentWindowWindowHandle, LOCTEXT("SelectOutputFolderTitle", "Select UGC output directory:").ToString(), DefaultDirectory, OutputDirectory))
		//{
		//}
	}
	else
	{
		FText PackageModError = FText::Format(
			LOCTEXT("PackageModError_UnsavedContent", "You must save all assets in {0} before you can share it."),
			FText::FromString(modName));

		FMessageDialog::Open(EAppMsgType::Ok, PackageModError);
	}
}

void FModPackager::PackageMod(const FString& ModName, const FString& OutputDirectory)
{
#if PLATFORM_WINDOWS
	FString Platform = TEXT("Windows");
	FString platformArg = TEXT("Win64");
	FText PlatformName = LOCTEXT("PlatformName_Windows", "Windows");
#elif PLATFORM_MAC
	FString Platform = TEXT("Mac");
	FString platformArg = TEXT("Mac");
	FText PlatformName = LOCTEXT("PlatformName_Mac", "Mac");
#elif PLATFORM_LINUX
	FString Platform = TEXT("Linux");
	FString platformArg = TEXT("Linux");
	FText PlatformName = LOCTEXT("PlatformName_Linux", "Linux");
#else
	FString Platform = TEXT("Desktop");
	FString platformArg = TEXT("Desktop");
	FText PlatformName = LOCTEXT("PlatformName_Desktop", "Desktop");
#endif
	IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();

	UModPakSubsystem* ModPakSubsystem = GEditor->GetEditorSubsystem<UModPakSubsystem>();

	int ChunkId = ModPakSubsystem->GetModChunkId(ModName);
	if (ChunkId < 0)
	{
		UE_LOG(LogTemp, Error, TEXT("chunk id not found for mod %s"), *ModName);
		return;
	}

	FString StagedPath = FPaths::ProjectSavedDir() / TEXT("StagedBuilds") / Platform / TEXT("CaissaBoard/Content/Paks");


	FString CommandLine = FString::Printf(TEXT("BuildCookRun Platform=%s"), *platformArg);

	CommandLine.Appendf(
		TEXT(
			" -Configuration=Shipping -Game -Build -Cook -Stage -NoCompileEditor -SkipBuildEditor -Pak -Project=\"%s\""),
		*FPaths::ConvertRelativePathToFull(FPaths::GetProjectFilePath()));

	FText PackagingText = FText::Format(
		LOCTEXT("ModEditor_PackagePluginTaskName", "Packaging {0}"), FText::FromString(ModName));

	FString PakRoot = FString::Printf(TEXT("pakchunk%d-%s"), ChunkId, *Platform);


	FString PakPath = FPaths::Combine(FPlatformProcess::UserSettingsDir(), FApp::GetProjectName(), TEXT("Saved"),
	                                  TEXT("Paks"));

	if (!FPaths::DirectoryExists(PakPath))
	{
		PlatformFile.CreateDirectoryTree(*PakPath);
	}

	FString SourcePak = FPaths::Combine(*StagedPath, *PakRoot);
	FString DestinationPak = FPaths::Combine(*PakPath, *ModName);

	UE_LOG(LogTemp, Display, TEXT("source = %s, dest=%s"), *SourcePak, *DestinationPak);

	IUATHelperModule::Get().CreateUatTask(CommandLine, PlatformName, PackagingText,
	                                      PackagingText,
	                                      FModEditorStyle::Get().GetBrush(TEXT("ModEditor.PackageModAction")), nullptr,
	                                      [this, SourcePak, DestinationPak](FString TaskResult, double TimeSec)
	                                      {
		                                      FText DialogMessage;

		                                      UE_LOG(LogTemp, Display, TEXT("result=%s in %f seconds"), *TaskResult,
		                                             TimeSec);
		                                      if (TaskResult == TEXT("Completed"))
		                                      {
			                                      DialogMessage = FText::Format(
				                                      NSLOCTEXT("Modding", "ModPackageSuccess",
				                                                "Mod available at {0}.pak"), FText::FromString(DestinationPak)
			                                      );
			                                      IPlatformFile& PlatformFile = FPlatformFileManager::Get().
				                                      GetPlatformFile();

			                                      TArray<FString> Extensions =
			                                      {
				                                      TEXT(".pak"),
				                                      TEXT(".utoc"),
				                                      TEXT(".ucas")
			                                      };
			                                      for (const auto& Extension : Extensions)
			                                      {
				                                      PlatformFile.CopyFile(
					                                      *(DestinationPak + Extension), *(SourcePak + Extension));
			                                      }
		                                      }
		                                      else
		                                      {
			                                      // Assume any other result string is a failure
			                                      DialogMessage = FText::Format(
				                                      NSLOCTEXT("Modding", "ModPackageFailure",
				                                                "Mod packaging FAILED after {0} seconds. Result: {1}"),
				                                      FText::AsNumber(TimeSec),
				                                      FText::FromString(TaskResult)
			                                      );
		                                      }
		                                      FMessageDialog::Open(EAppMsgType::Ok, DialogMessage);
	                                      });
}


void FModPackager::GeneratePackagerMenuContent(FMenuBuilder& MenuBuilder)
{
	UE_LOG(LogTemp, Display, TEXT("GeneratePackagerMenuContent"));
	GetAvailableUGCCommands();
	GeneratePackagerMenuContent_Internal(MenuBuilder, UGCCommands);
}

TSharedRef<SWidget> FModPackager::GeneratePackagerComboButtonContent()
{
	UE_LOG(LogTemp, Display, TEXT("GeneratePackagerComboButtonContent"));

	GetAvailableUGCCommands();

	// Regenerate the game mod commands

	// Regenerate the action list
	TSharedPtr<FUICommandList> GameModActionsList = MakeShareable(new FUICommandList);

	UE_LOG(LogTemp, Display, TEXT("%d actions"), UGCCommands.Num());

	for (int32 Index = 0; Index < UGCCommands.Num(); ++Index)
	{
		check(UGCCommands[Index] != nullptr);

		UE_LOG(LogTemp, Display, TEXT("command %s - %s - %s"),
		       *UGCCommands[Index]->GetCommandName().ToString(), *UGCCommands[Index]->GetLabel().ToString(),
		       *UGCCommands[Index]->GetDescription().ToString());

		GameModActionsList->MapAction(
			UGCCommands[Index],
			FExecuteAction::CreateRaw(this, &FModPackager::OpenModPackager, UGCCommands[Index]->GetLabel().ToString()),
			FCanExecuteAction()
		);
	}

	// Show the drop down menu
	const bool bShouldCloseWindowAfterMenuSelection = true;
	FMenuBuilder MenuBuilder(bShouldCloseWindowAfterMenuSelection, GameModActionsList);

	MenuBuilder.BeginSection(NAME_None, LOCTEXT("PackageMod", "Share..."));
	{
		GeneratePackagerMenuContent_Internal(MenuBuilder, UGCCommands);
	}
	MenuBuilder.EndSection();

	return MenuBuilder.MakeWidget();
}


void FModPackager::GetAvailableUGCCommands()
{
	UE_LOG(LogTemp, Display, TEXT("getting mods commands"));
	if (UGCCommands.Num() > 0)
	{
		// Unregister UI Commands
		FModEditorCommands::Get().UnregisterModsCommands(UGCCommands);
	}
	UE_LOG(LogTemp, Display, TEXT("unregistered"));
	UModPakSubsystem* ModPakSubsystem = GEditor->GetEditorSubsystem<UModPakSubsystem>();

	UGCCommands.Empty(ModPakSubsystem->ModsMap.Num());

	UE_LOG(LogTemp, Display, TEXT("registering mods commands..."));
	UGCCommands = FModEditorCommands::Get().RegisterModsCommands();


	for (int32 Index = 0; Index < UGCCommands.Num(); ++Index)
	{
		check(UGCCommands[Index] != nullptr);

		UE_LOG(LogTemp, Display, TEXT("command %s - %s - %s"),
		       *UGCCommands[Index]->GetCommandName().ToString(), *UGCCommands[Index]->GetLabel().ToString(),
		       *UGCCommands[Index]->GetDescription().ToString());
	}
}

void FModPackager::GeneratePackagerMenuContent_Internal(FMenuBuilder& MenuBuilder,
                                                        const TArray<TSharedPtr<FUICommandInfo>>& Commands)
{
	UE_LOG(LogTemp, Display, TEXT("GeneratePackagerMenuContent_Internal"));
	for (TSharedPtr<FUICommandInfo> Command : Commands)
	{
		MenuBuilder.AddMenuEntry(Command, NAME_None, TAttribute<FText>(), TAttribute<FText>(),
		                         FSlateIcon(FModEditorStyle::GetStyleSetName(), "ModEditor.Folder"));
	}
}

bool FModPackager::IsAllContentSaved(const FString& modName)
{
	bool bAllContentSaved = true;

	TArray<UPackage*> UnsavedPackages;
	FEditorFileUtils::GetDirtyContentPackages(UnsavedPackages);
	FEditorFileUtils::GetDirtyWorldPackages(UnsavedPackages);

	if (UnsavedPackages.Num() > 0)
	{
		FString PluginBaseDir = modName;

		for (UPackage* Package : UnsavedPackages)
		{
			FString PackageFilename;
			if (FPackageName::TryConvertLongPackageNameToFilename(Package->GetName(), PackageFilename))
			{
				if (PackageFilename.Find(PluginBaseDir) == 0)
				{
					bAllContentSaved = false;
					break;
				}
			}
		}
	}

	return bAllContentSaved;
}

#undef LOCTEXT_NAMESPACE
