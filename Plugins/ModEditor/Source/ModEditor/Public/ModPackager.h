#pragma once

#include "CoreMinimal.h"


struct FOplogChunkInfo
{
	FString RelativeFileName;
	FIoChunkId ChunkId;
};

struct FOplogPackageInfo
{
	FName PackageName;
	TArray<FOplogChunkInfo, TInlineAllocator<1>> PackageDataChunks;
	TArray<FOplogChunkInfo> BulkDataChunks;
};


class FModPackager : public TSharedFromThis<FModPackager>
{
public:
	FModPackager();
	~FModPackager();

	void OpenModPackager(FString modName);

	void PackageMod(const FString& ModName, const FString& OutputDirectory);

	/** Generates submenu content for the plugin packager command */
	void GeneratePackagerMenuContent(class FMenuBuilder& MenuBuilder);

	/** Generates the menu content for the plugin packager toolbar button */
	TSharedRef<SWidget> GeneratePackagerComboButtonContent();

	/** Gets all available game mod plugins and registers command info for them */
	void GetAvailableUGCCommands();

private:


	/** Generates menu content for the supplied set of commands */
	void GeneratePackagerMenuContent_Internal(class FMenuBuilder& MenuBuilder, const TArray<TSharedPtr<FUICommandInfo>>& Commands);

	/**
	* Checks if a plugin has any unsaved content
	*
	* @param	Plugin			The plugin to check for unsaved content
	* @return	True if all mod content has been saved, false otherwise
	*/
	bool IsAllContentSaved(const FString& modName);

private:
	TArray<TSharedPtr<class FUICommandInfo>> UGCCommands;
};
