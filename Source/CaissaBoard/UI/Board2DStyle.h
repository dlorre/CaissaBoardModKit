 // Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "BoardStyle.h"

#include "Board2DStyle.generated.h"


/**
 *
 */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FBoard2DStyle : public FBoardStyle
{
	GENERATED_USTRUCT_BODY()
public:

	FBoard2DStyle();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Texture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D BoardSize;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D GridPosition;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D GridSize;
};