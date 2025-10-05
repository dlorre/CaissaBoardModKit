// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"

#include "BoardStyle.generated.h"
/**
 *
 */
USTRUCT(BlueprintType)
struct CAISSABOARD_API FBoardStyle : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
public:
	FBoardStyle();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName BoardType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UStaticMesh* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UMaterialInstance* Material;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Scale;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* SquaresLabels;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* BackSquaresLabels;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DecalSize;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Square)
	FVector2D SquareSize;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Square)
	FVector SquareExtent;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Square)
	FVector2D SquareOffset;

	virtual FString ToString() const;
};