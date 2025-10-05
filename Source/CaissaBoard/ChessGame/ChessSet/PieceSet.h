// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"

#include "../../Actors/PieceIndex.h"


#include "PieceSet.generated.h"
 /**
  *
  */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FPieceSet : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
public:
	FPieceSet();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FName> PieceTypes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FPieceIndex> PieceIndices;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int NumPieces;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int NumCapturePositions;
};