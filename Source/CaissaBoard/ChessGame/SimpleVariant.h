// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"

#include "SimpleVariant.generated.h"
 /**
  *
  */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FSimpleVariant : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName BoardType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName PieceSet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<int> Positions;
};