// Copyright © 2021-2025, Dominique Lorre, All rights reserved


#include "BoardStyle.h"

FBoardStyle::FBoardStyle() : Mesh(nullptr), Material(nullptr),
                             Rotation(), Scale(FVector(1, 1, 1)),
                             SquaresLabels(nullptr), BackSquaresLabels(nullptr), DecalSize(),
                             SquareSize(),
                             SquareExtent(),
                             SquareOffset()
{
}

FString FBoardStyle::ToString() const
{
	return FString::Printf(
		TEXT("BoardType: %s, DecalSize: %s, SquareSize: %s, SquareExtent: %s, SquareOffset: %s"), *BoardType.ToString(),
		*DecalSize.ToString(), *SquareSize.ToString(), *SquareExtent.ToString(), *SquareOffset.ToString());
}
