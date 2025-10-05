// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "BoardStyle.h"

#include "Board3DStyle.generated.h"
/**
 *
 */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FBoard3DStyle : public FBoardStyle
{
	GENERATED_USTRUCT_BODY()
public:
	FBoard3DStyle();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Level;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* Komadai;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector KomadaiOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector KomadaiPieceOffset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator KomadaiRotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector2D PieceSpacing;

	
};
