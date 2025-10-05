// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"

#include "PieceIndex.generated.h"



/**
 * 
 */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FPieceIndex
{
	GENERATED_USTRUCT_BODY()
public:
	FPieceIndex();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 PieceType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 Color;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int Index;

	bool operator==(const FPieceIndex& other)
	{
		return other.PieceType == PieceType && other.Color == Color && other.Index == Index;
	}
};