// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"

#include "SelectionStyle.h"


#include "PieceStyle.generated.h"
 /**
  *
  */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FPieceStyle : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
public:
	FPieceStyle();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName PieceSet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Scale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Offset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ESelectionStyle SelectionStyle;
};