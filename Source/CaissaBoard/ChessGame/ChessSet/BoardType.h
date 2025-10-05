// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"


#include "BoardType.generated.h"
 /**
  *
  */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FBoardType : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
public:
	FBoardType();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int NumFiles; // aka column or X

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int NumRanks; // aka row or Y
};