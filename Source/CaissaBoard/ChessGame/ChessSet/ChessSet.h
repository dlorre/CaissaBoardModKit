// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"


#include "ChessSet.generated.h"
 /**
  *
  */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FChessSet : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
public:
	FChessSet();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName BoardType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName PieceSet;
};