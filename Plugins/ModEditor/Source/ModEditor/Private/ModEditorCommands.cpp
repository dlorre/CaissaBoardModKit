// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#include "ModEditorCommands.h"
#include "ModPakSubsystem.h"
#include "Interfaces/IPluginManager.h"

#define LOCTEXT_NAMESPACE "FModEditorModule"

static const FName FModEditorCommandsContext("ModEditorCommandsContext");

void FModEditorCommands::RegisterCommands()
{
	UI_COMMAND(CreateModWindow, "Caissa Board Mod Creator", "Create a mod for Caissa Board", EUserInterfaceActionType::Button, FInputChord());
	UI_COMMAND(PackageModAction, "Caissa Board Mod Packager", "Package the created mods", EUserInterfaceActionType::Button, FInputChord());
}

TArray<TSharedPtr<FUICommandInfo>> FModEditorCommands::RegisterModsCommands() const
{
	UE_LOG(LogTemp, Display, TEXT("RegisterModsCommands"));

	UModPakSubsystem* ModPakSubsystem = GEditor->GetEditorSubsystem<UModPakSubsystem>();

	TArray<TSharedPtr<FUICommandInfo>> AvailableUGCActions;
	AvailableUGCActions.Reserve(ModPakSubsystem->ModsMap.Num());

	FModEditorCommands* MutableThis = const_cast<FModEditorCommands*>(this);

	UE_LOG(LogTemp, Display, TEXT("mod maps %d elem"), ModPakSubsystem->ModsMap.Num());

	for (const auto& Pair : ModPakSubsystem->ModsMap)
	{
		TSharedPtr<FUICommandInfo> NewAction = MakeShareable(new FUICommandInfo(GetContext().GetContextName()));
		check(NewAction.IsValid());

		int32 Index = AvailableUGCActions.Add(NewAction);
		FString CommandName = "ModEditorUGC_" + Pair.Value;

		UE_LOG(LogTemp, Display, TEXT("mod map %d -> %s"), Pair.Key, *Pair.Value);

		FUICommandInfo::MakeCommandInfo(MutableThis->AsShared(),
			AvailableUGCActions[Index],
			FName(*CommandName),
			FText::FromString(Pair.Value),
			FText::AsNumber(Pair.Key),
			FSlateIcon(),
			EUserInterfaceActionType::Button,
			FInputChord());
	}
	return AvailableUGCActions;
}


void FModEditorCommands::UnregisterModsCommands(TArray<TSharedPtr<FUICommandInfo>>& UICommands) const
{
	UE_LOG(LogTemp, Display, TEXT("UnregisterModsCommands"));
	FModEditorCommands* MutableThis = const_cast<FModEditorCommands*>(this);

	for (TSharedPtr<FUICommandInfo> Command : UICommands)
	{
		FUICommandInfo::UnregisterCommandInfo(MutableThis->AsShared(), Command.ToSharedRef());
	}
}

#undef LOCTEXT_NAMESPACE
