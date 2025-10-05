// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "Framework/Commands/Commands.h"
#include "ModEditorStyle.h"

class FModEditorCommands : public TCommands<FModEditorCommands>
{
public:

	FModEditorCommands()
		: TCommands<FModEditorCommands>(TEXT("ModEditor"), NSLOCTEXT("Contexts", "ModEditor", "ModEditor Plugin"), NAME_None, FModEditorStyle::GetStyleSetName())
	{
	}

	// TCommands<> interface
	virtual void RegisterCommands() override;

	TArray<TSharedPtr<FUICommandInfo>> RegisterModsCommands() const;

	void UnregisterModsCommands(TArray<TSharedPtr<FUICommandInfo>>& UICommands) const;

public:
	TSharedPtr< FUICommandInfo > CreateModWindow;
	TSharedPtr< FUICommandInfo > PackageModAction;
};