#include "ModPakSubsystem.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/PrimaryAssetLabel.h"

#include "EditorUtilityWidgetBlueprint.h"
#include "EditorUtilitySubsystem.h"

void UModPakSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	TArray<FString> Directories;

	CurrentEditorUtilityWidget = nullptr;
	CurrentEditorUtilityWidgetTabId = NAME_None;

	FString FinalPath = FPackageName::LongPackageNameToFilename(TEXT("/Game")) / TEXT("*");

	UE_LOG(LogTemp, Display, TEXT("final path=%s"), *FinalPath);

	IFileManager::Get().FindFiles(Directories, *FinalPath, false, true);

	UE_LOG(LogTemp, Display, TEXT("%d directories"), Directories.Num());

	FAssetRegistryModule& AssetRegistry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
	TArray<FAssetData> AssetData;
	AssetRegistry.Get().GetAssetsByClass(UPrimaryAssetLabel::StaticClass()->GetClassPathName(), AssetData);
	for (int i = 0; i < AssetData.Num(); i++) {
		UPrimaryAssetLabel* PrimaryAssetLabel = Cast<UPrimaryAssetLabel>(AssetData[i].GetAsset());
		if (PrimaryAssetLabel != nullptr) {
			UE_LOG(LogTemp, Display, TEXT("asset->%s with Id=%d"), *AssetData[i].GetFullName(), PrimaryAssetLabel->Rules.ChunkId);
			FString PrimaryAssetLabelName = AssetData[i].AssetName.ToString();
			if (PrimaryAssetLabelName.Len() > 4 && PrimaryAssetLabelName.StartsWith(TEXT("PAL_")))
			{
				auto Path = FPaths::GetPath(AssetData[i].GetFullName());
				FString ModName = FPaths::GetCleanFilename(Path);
				ModsMap.Add(PrimaryAssetLabel->Rules.ChunkId, ModName);
			}
		}
	}
}

void UModPakSubsystem::Deinitialize()
{
}

void UModPakSubsystem::AddMod(int ChunkId, const FString& ModName)
{
	ModsMap.Add(ChunkId, ModName);
}

int32 UModPakSubsystem::GetModChunkId(const FString& ModName)
{
	FString DirectoryName = TEXT("");

	const int32* Key = ModsMap.FindKey(ModName);
	if (Key != nullptr)
	{
		return *Key;
	}
	return -1;
}

void UModPakSubsystem::SpawnAndRegisterTab(UEditorUtilityWidgetBlueprint* Blueprint)
{
	if (CurrentEditorUtilityWidgetTabId != NAME_None)
	{
		CloseAndUnregisterCurrentTab();
	}
	if (IsValid(Blueprint))
	{
		FName TabId;
		UEditorUtilitySubsystem* EditorUtilitySubsystem = GEditor->GetEditorSubsystem<UEditorUtilitySubsystem>();

		CurrentEditorUtilityWidget = EditorUtilitySubsystem->SpawnAndRegisterTabAndGetID(Blueprint, TabId);
		CurrentEditorUtilityWidgetTabId = TabId;
	}
}

void UModPakSubsystem::CloseAndUnregisterCurrentTab()
{
	if (CurrentEditorUtilityWidgetTabId != NAME_None)
	{
		UEditorUtilitySubsystem* EditorUtilitySubsystem = GEditor->GetEditorSubsystem<UEditorUtilitySubsystem>();
		EditorUtilitySubsystem->UnregisterTabByID(CurrentEditorUtilityWidgetTabId);
		CurrentEditorUtilityWidgetTabId = NAME_None;
	}
	CurrentEditorUtilityWidget = nullptr;
}

