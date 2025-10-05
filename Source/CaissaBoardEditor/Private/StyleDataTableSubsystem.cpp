#include "StyleDataTableSubsystem.h"



#if WITH_EDITOR
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"

#include "ContentBrowserItemPath.h"
#include "ContentBrowserModule.h"
#include "IContentBrowserSingleton.h"

//#include "DataTableEditorModule.h"
//#include "IDataTableEditor.h"

#include "Factories/Factory.h"
#include "Factories/DataTableFactory.h"

#include "FileHelpers.h"


void UStyleDataTableSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{

}

void UStyleDataTableSubsystem::Deinitialize()
{
}

void UStyleDataTableSubsystem::AddBoard2DStyle(const FName& RowName, const FBoard2DStyle& Style)
{
    static const FString Root = TEXT("DT_Board2DStyle");
    UDataTable* StyleTable = FindOrCreateDataTable(Root, FBoard2DStyle::StaticStruct());
    if (IsValid(StyleTable))
    {
        StyleTable->AddRow(RowName, Style);
        StyleTable->MarkPackageDirty();

        GEditor->RedrawAllViewports(); // This is a last resor

    }

}

void UStyleDataTableSubsystem::AddBoard3DStyle(const FName& RowName, const FBoard3DStyle& Style)
{
    static const FString Root = TEXT("DT_Board3DStyle");

    UDataTable* StyleTable = FindOrCreateDataTable(Root, FBoard3DStyle::StaticStruct());
    if (IsValid(StyleTable))
    {
        StyleTable->AddRow(RowName, Style);
        StyleTable->MarkPackageDirty();

        GEditor->RedrawAllViewports(); // This is a last resor
    }
}

void UStyleDataTableSubsystem::AddPiece2DStyle(const FName& RowName, const FPiece2DStyle& Style)
{
    static const FString Root = TEXT("DT_Piece2DStyle");

    UDataTable* StyleTable = FindOrCreateDataTable(Root, FPiece2DStyle::StaticStruct());
    if (IsValid(StyleTable))
    {
        StyleTable->AddRow(RowName, Style);
        StyleTable->MarkPackageDirty();

        GEditor->RedrawAllViewports(); // This is a last resor
    }
}

void UStyleDataTableSubsystem::AddPiece3DStyle(const FName& RowName, const FPiece3DStyle& Style)
{
#if WITH_EDITOR
    static const FString root = TEXT("DT_Piece3DStyle");

    UDataTable* StyleTable = FindOrCreateDataTable(root, FPiece3DStyle::StaticStruct());
    if (IsValid(StyleTable))
    {
        TArray<UPackage*> packagesToUpdate;
        StyleTable->AddRow(RowName, Style);
        packagesToUpdate.Add(StyleTable->GetPackage());
        UEditorLoadingAndSavingUtils::SavePackages(packagesToUpdate, false);
        UPackageTools::ReloadPackages(packagesToUpdate);
    }
#endif
}

UDataTable* UStyleDataTableSubsystem::FindOrCreateDataTable(const FString& Root, UScriptStruct* TableStruct)
{
    UDataTable* StyleTable = nullptr;
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::Get().LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

    FAssetToolsModule& AssetToolsModule = FModuleManager::Get().LoadModuleChecked<FAssetToolsModule>("AssetTools");
    IAssetTools& AssetTools = AssetToolsModule.Get();

    IContentBrowserSingleton& ContentBrowser = FModuleManager::LoadModuleChecked<FContentBrowserModule>("ContentBrowser").Get();
    const FContentBrowserItemPath CurrentPath = ContentBrowser.GetCurrentPath();
    UE_LOG(LogTemp, Display, TEXT("current path: internal=[%s], virtual=[%s]"), *CurrentPath.GetInternalPathString(), *CurrentPath.GetVirtualPathString());

    FString BaseName = CurrentPath.GetInternalPathString() / Root;
    FString Path = BaseName + TEXT(".") + Root;

    FSoftObjectPath objectPath(Path);

    // Create an array to store the found asset data
    TArray<FAssetData> AssetData;

    // Create a filter to search for DataTables in the specified path
    FARFilter Filter;
    Filter.ClassPaths.Add(UDataTable::StaticClass()->GetClassPathName());
    Filter.PackagePaths.Add(FName(CurrentPath.GetInternalPathString()));

    // Query the asset registry with the filter
    AssetRegistry.GetAssets(Filter, AssetData);

    for (const FAssetData& assetData : AssetData)
    {
        UDataTable* dataTable = Cast<UDataTable>(assetData.GetAsset());
        if (dataTable->RowStruct == TableStruct)
        {
            StyleTable = dataTable;
            break;
        }
    }

    if (!IsValid(StyleTable))
    {
        UE_LOG(LogTemp, Display, TEXT("%s NOT found at %s"), *Root, *BaseName);

        FString PackageName, Name;

        AssetTools.CreateUniqueAssetName(BaseName, TEXT(""), PackageName, Name);
        UE_LOG(LogTemp, Display, TEXT("PackageName=%s, Name=%s"), *PackageName, *Name);

        const FString PackagePath = FPackageName::GetLongPackagePath(PackageName);
        UE_LOG(LogTemp, Display, TEXT("PackagePath=%s"), *PackagePath);

        UDataTableFactory* MyFactory = NewObject<UDataTableFactory>(UDataTableFactory::StaticClass());

        if (IsValid(MyFactory))
        {
            UE_LOG(LogTemp, Display, TEXT("factory valid"));
        }


        StyleTable = Cast< UDataTable>(AssetToolsModule.Get().CreateAsset(Name, PackagePath, UDataTable::StaticClass(), nullptr));
        if (IsValid(StyleTable))
        {
            UE_LOG(LogTemp, Display, TEXT("Table created"));
            TArray<UPackage*> packagesToSave;

            StyleTable->RowStruct = TableStruct;
            packagesToSave.Add(StyleTable->GetPackage());
            UEditorLoadingAndSavingUtils::SavePackages(packagesToSave, true);

            FAssetRegistryModule::AssetCreated(StyleTable);
        }
        else
        {
            UE_LOG(LogTemp, Display, TEXT("Table NOT created"));
        }

    }
    return StyleTable;
}
#endif