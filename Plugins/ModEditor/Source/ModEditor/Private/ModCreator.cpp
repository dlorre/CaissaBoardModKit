#include "ModCreator.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetToolsModule.h"
#include "Engine/PrimaryAssetLabel.h" // Include for PrimaryAssetLabel
#include "FileHelpers.h"
#include "IAssetTools.h"
#include "Factories/DataAssetFactory.h"
#include "Factories/Factory.h"
#include "HAL/FileManager.h"
#include "Misc/MessageDialog.h"
#include "UObject/SavePackage.h"



#include "ContentBrowserModule.h"
#include "IContentBrowserSingleton.h"

#if WITH_EDITOR
#include "EditorAssetLibrary.h"
#include "EditorDirectories.h"
#include "EditorUtilityWidget.h"
#include "EditorUtilityWidgetBlueprint.h"
#include "EditorUtilitySubsystem.h"
#endif

#include "Widgets/Input/SEditableText.h"
#include "Widgets/Input/SNumericEntryBox.h"

#include "ModPakSubsystem.h"

#define LOCTEXT_NAMESPACE "FModEditorModule"

const FName FModCreator::ModEditorPluginCreatorName("ModEditorPluginCreator");

FModCreator::FModCreator()
{
    // No longer registering a tab spawner
}

FModCreator::~FModCreator()
{
    // No longer unregistering a tab spawner
}


bool FModCreator::CreateFolderAndAssets(const FString& NewModName, int32 chunkId)
{
    FString RootName = NewModName;
    FString AbsoluteFolderPath;
    FString FolderName = TEXT("/Game/") + RootName;

    if (!FPackageName::TryConvertLongPackageNameToFilename(FolderName, AbsoluteFolderPath))
    {
        FMessageDialog::Open(EAppMsgType::Ok,
            FText::Format(LOCTEXT("ConversionFailed", "Could not convert folder path {0} to absolute."), FText::FromString(FolderName)));
        return false;
    }
    if (!IFileManager::Get().MakeDirectory(*AbsoluteFolderPath, true))
    {
        FMessageDialog::Open(EAppMsgType::Ok,
            FText::Format(LOCTEXT("CreateFolderFailed", "Could not create folder at {0}."), FText::FromString(AbsoluteFolderPath)));
        return false;
    }
    // (This function remains the same as in previous responses)
    // ... (Code from previous responses)
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::Get().LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    FAssetToolsModule& AssetToolsModule = FModuleManager::Get().LoadModuleChecked<FAssetToolsModule>("AssetTools");
    IAssetTools& AssetTools = AssetToolsModule.Get();

    UE_LOG(LogTemp, Display, TEXT("AbsoluteFolderPath=%s, FolderName=%s"), *AbsoluteFolderPath, *FolderName);
    FString PackageName, Name;
    FString BaseName = FString::Printf(TEXT("/Game/%s/PAL_Mod%05d"), *RootName, chunkId);
    UE_LOG(LogTemp, Display, TEXT("base name=%s"), *BaseName);

    AssetToolsModule.Get().CreateUniqueAssetName(BaseName, TEXT(""), PackageName, Name);
    UE_LOG(LogTemp, Display, TEXT("PackageName=%s, Name=%s"), *PackageName, *Name);

    const FString PackagePath = FPackageName::GetLongPackagePath(PackageName);
    UE_LOG(LogTemp, Display, TEXT("PackagePath=%s"), *PackagePath);

    UPackage* package = CreatePackage(*PackageName);
    UDataAssetFactory* MyFactory = NewObject<UDataAssetFactory>(UDataAssetFactory::StaticClass()); 

    
    FEditorDirectories::Get().SetLastDirectory(ELastDirectory::NEW_ASSET, PackagePath);

    UPrimaryAssetLabel* NewObject = Cast<UPrimaryAssetLabel>(AssetToolsModule.Get().CreateAsset(Name, PackagePath, UPrimaryAssetLabel::StaticClass(), MyFactory));
    if (IsValid(NewObject))
    {
        TArray<UPackage*> packagesToSave;

        NewObject->Rules.ChunkId = chunkId;
        NewObject->Rules.CookRule = EPrimaryAssetCookRule::AlwaysCook;
        NewObject->Rules.bApplyRecursively = true;
        NewObject->Rules.Priority = 1;

        NewObject->bLabelAssetsInMyDirectory = true;
        NewObject->bIsRuntimeLabel = false;
        NewObject->bIncludeRedirectors = true;

        //NewObject->ExplicitAssets.Add();

        UModPakSubsystem* modPakSubsystem = GEditor->GetEditorSubsystem<UModPakSubsystem>();

        modPakSubsystem->AddMod(chunkId, NewModName);

        packagesToSave.Add(NewObject->GetPackage());

        UEditorLoadingAndSavingUtils::SavePackages(packagesToSave, true);
        return true;
    }
    return false;
}


// Example usage:
void FModCreator::CreateMod()
{
    bool bConfirm = false;
    int chunkId = 6464;
    FString ModName = TEXT("NewMod");


    TSharedRef<SWindow> InputWindow = SNew(SWindow)
        .Title(LOCTEXT("ModNameInputWindowTitle", "Create New Mod"))
        .ClientSize(FVector2D(600, 320))
        .SupportsMaximize(false)
        .SupportsMinimize(false)
        [
            SNew(SVerticalBox)
                + SVerticalBox::Slot()
                .Padding(10)
                [
                    SNew(SHorizontalBox)
                        + SHorizontalBox::Slot()
                        .AutoWidth()
                        .VAlign(VAlign_Center)
                        .Padding(10)
                        [
                            SNew(STextBlock)
                                .Text(LOCTEXT("ModName_Label", "Mod Name: "))
                        ]
                        + SHorizontalBox::Slot()
                        .AutoWidth()
                        .HAlign(HAlign_Right)
                        .Padding(10)
                        [
                            SNew(SEditableTextBox)
                                .ToolTipText(LOCTEXT("ModNameInput", "Mod Name."))
                                .HintText(LOCTEXT("ModNameInputHint", "Enter Mod Name"))
                                .Text(FText::FromString(ModName))
                                .OnTextChanged_Lambda([&](const FText& Text) { //Capture the text as it changes
                                ModName = Text.ToString();
                                    })
                        ]

                ]
                + SVerticalBox::Slot()
                .Padding(10)
                [
                    SNew(SHorizontalBox)
                        + SHorizontalBox::Slot()
                        .AutoWidth()
                        .VAlign(VAlign_Center)
                        .Padding(10)
                        [
                            SNew(STextBlock)
                                .Text(LOCTEXT("ChunkId_Label", "Chunk Id: "))
                        ]
                        + SHorizontalBox::Slot()
                        .AutoWidth()
                        .HAlign(HAlign_Right)
                        .Padding(10)
                        [
                            SNew(SSpinBox<int32>)
                                .ToolTipText(LOCTEXT("ChunkId", "Chunk Id to use."))
                                .MinValue(6400)
                                .MaxValue(10000)
                                .MinSliderValue(6400)
                                .MaxSliderValue(10000)
                                .Value(chunkId)
                                .OnValueChanged(SNumericEntryBox<int32>::FOnValueChanged::CreateLambda([this, &chunkId](int32 Value)
                                    {
                                        chunkId = Value;
                                    }))
                        ]
                ]
                + SVerticalBox::Slot()
                .FillHeight(1.0f)
                .Padding(10)
                [
                    SNew(STextBlock)
                        .ToolTipText(LOCTEXT("UniqueNameId_Tooltip", "Unique name and chunk Id"))
                        .Text(LOCTEXT("UniqueNameId", "Pick an unique name and chunk Id for your mod. The editor will issue a warning if you use the same chunk Id twice. If two or more of your mods have the same chunkIds their content will end in the same pak file.."))
                        .ColorAndOpacity(FLinearColor::Yellow)
                        .AutoWrapText(true)
                        .WrappingPolicy(ETextWrappingPolicy::DefaultWrapping)
                ]
                + SVerticalBox::Slot()
                .HAlign(HAlign_Right)
                .Padding(10)
                [
                    SNew(SHorizontalBox)
                        + SHorizontalBox::Slot()
                        .AutoWidth()
                        .Padding(5)
                        .VAlign(VAlign_Center)
                        [
                            SNew(SButton)
                                .Text(LOCTEXT("OKButton", "OK"))
                                .OnClicked_Lambda([&]() {
                                bConfirm = true;
                                InputWindow->RequestDestroyWindow();
                                return FReply::Handled();
                                    })
                        ]
                        + SHorizontalBox::Slot()
                        .AutoWidth()
                        .Padding(5)
                        .VAlign(VAlign_Center)
                        [
                            SNew(SButton)
                                .Text(LOCTEXT("CancelButton", "Cancel"))
                                .OnClicked_Lambda([&]() {
                                InputWindow->RequestDestroyWindow();
                                return FReply::Handled();
                                    })
                        ]
                ]
        ];




    FSlateApplication::Get().AddModalWindow(InputWindow, FSlateApplication::Get().GetActiveTopLevelWindow());

    UE_LOG(LogTemp, Display, TEXT("confirm=%d, creating mod %s with chunk id %d"), bConfirm, *ModName, chunkId);
    if (bConfirm && !ModName.IsEmpty())
    {
        CreateFolderAndAssets(ModName, chunkId);
    }
}

void FModCreator::Add2DBoard()
{
    static const FString ref = TEXT("/Script/Blutility.EditorUtilityWidgetBlueprint'/ModEditor/EUW_Board2D.EUW_Board2D'");
    SpawnTab(ref);
}

void FModCreator::Add3DBoard()
{
    static const FString ref = TEXT("/Script/Blutility.EditorUtilityWidgetBlueprint'/ModEditor/EUW_Board3D.EUW_Board3D'");
    SpawnTab(ref);
}

void FModCreator::Add2DPieces()
{
    static const FString ref = TEXT("/Script/Blutility.EditorUtilityWidgetBlueprint'/ModEditor/EUW_Piece2D.EUW_Piece2D'");
    SpawnTab(ref);
}

void FModCreator::Add3DPieces()
{
    static const FString ref = TEXT("/Script/Blutility.EditorUtilityWidgetBlueprint'/ModEditor/EUW_Piece3D.EUW_Piece3D'");
    SpawnTab(ref);
}

TObjectPtr<UObject> FModCreator::CreateAsset(const FString& AssetPath, UClass* AssetClass)
{
    FAssetToolsModule& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools");
    return TObjectPtr<UObject>();
}

void FModCreator::SpawnTab(const FString& blueprintReference)
{
    UModPakSubsystem* modPakSubsystem = GEditor->GetEditorSubsystem<UModPakSubsystem>();

    UObject* object = UEditorAssetLibrary::LoadAsset(blueprintReference);
    if (IsValid(object))
    {
        UEditorUtilityWidgetBlueprint* blueprint = Cast<UEditorUtilityWidgetBlueprint>(object);
        if (IsValid(blueprint))
        {
            modPakSubsystem->SpawnAndRegisterTab(blueprint);
        }
    }
}




#undef LOCTEXT_NAMESPACE