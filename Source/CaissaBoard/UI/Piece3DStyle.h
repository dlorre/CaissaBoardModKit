// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "PieceStyle.h"

#include "Piece3DStyle.generated.h"
 /**
  *
  */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FPiece3DStyle : public FPieceStyle
{
	GENERATED_USTRUCT_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UStaticMesh*> Meshes;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UMaterialInterface*> Materials;
};