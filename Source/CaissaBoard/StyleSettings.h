// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"

#include "StyleSettings.generated.h"

class UCompositeDataTable;
class ABoard;

UCLASS(Config = Game, defaultconfig, meta = (DisplayName = "Style Settings")) 
class CAISSABOARD_API UStyleSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "General", AdvancedDisplay)
	TSubclassOf<ABoard> Board2DClass;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "General", AdvancedDisplay)
	TSubclassOf<ABoard> Board3DClass;

	/* Soft path will be converted to content reference before use */
	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "General", AdvancedDisplay)
	TSoftObjectPtr<UCompositeDataTable> Board2DStylePath;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "General", AdvancedDisplay)
	TSoftObjectPtr<UCompositeDataTable> Board3DStylePath;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "General", AdvancedDisplay)
	TSoftObjectPtr<UCompositeDataTable> Piece2DStylePath;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "General", AdvancedDisplay)
	TSoftObjectPtr<UCompositeDataTable> Piece3DStylePath;

	UPROPERTY(Config, EditAnywhere, BlueprintReadOnly, Category = "General", AdvancedDisplay)
	TSoftObjectPtr<UCompositeDataTable> BoardMapStylePath;


	UStyleSettings(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};