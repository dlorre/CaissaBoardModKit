// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "Modules/ModuleManager.h"

class FToolBarBuilder;
class FMenuBuilder;


class FModEditorModule : public IModuleInterface
{
public:

	FModEditorModule();

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
	
	/** This function will be bound to Command (by default it will bring up plugin window) */
	void PluginButtonClicked();
	
private:

	void RegisterMenus();


	TSharedPtr<class FModCreator> ModCreator;
	TSharedPtr<class FModPackager> ModPackager;
	TSharedPtr<class FUICommandList> PluginCommands;
};
