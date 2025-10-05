// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "PieceStyle.h"

#include "Piece2DStyle.generated.h"

class UPaperSprite;

 /**
  *
  */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FPiece2DStyle : public FPieceStyle
{
	GENERATED_USTRUCT_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UTexture2D*> Textures;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UMaterialInstance*> Materials;
};