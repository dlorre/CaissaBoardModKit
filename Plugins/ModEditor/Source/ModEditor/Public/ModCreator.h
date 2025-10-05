#pragma once


class FModCreator : public TSharedFromThis<FModCreator>
{
public:

	FModCreator();
	~FModCreator();


	bool CreateFolderAndAssets(const FString& Name, int32 chunkId);

	/** The name to use when creating the tab for the tab spawner */
	static const FName ModEditorPluginCreatorName;
	void CreateMod();

	void Add2DBoard();
	void Add3DBoard();
	void Add2DPieces();
	void Add3DPieces();


private:

	TObjectPtr<UObject> CreateAsset(const FString& AssetPath, UClass* AssetClass);

	void SpawnTab(const FString& blueprintReference);
};