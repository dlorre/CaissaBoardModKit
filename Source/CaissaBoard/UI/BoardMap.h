// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"


#include "BoardMap.generated.h"
 /**
  *
  */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FBoardMap : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
public:
	FBoardMap();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool Is2D;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool Is3D;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UWorld> World;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UTexture2D> Preview;

};