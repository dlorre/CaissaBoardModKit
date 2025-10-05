// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once


#include "ChessConstants.generated.h"


/**
 * 
 */
UCLASS()
class CAISSABOARD_API UChessConstants : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:

    static const uint8 PIECETYPE_NONE = 255;
    static const uint8 PIECEINDEX_NONE = 255;
    static const uint8 COLOR_NONE = 255;
    static const uint8 NO_SIDE = 255;
    static const uint8 NO_SQUARE = 255;
    static const uint8 COLOR_WHITE = 0;
    static const uint8 COLOR_BLACK = 1;
    static const uint8 WHITE_SIDE = 0; // Chess
    static const uint8 BLACK_SIDE = 1; // Chess, Xiangqi

    static const uint8 GOTE = 0; // Shogi
    static const uint8 SENTE = 1; // Shogi

    static const uint8 RED_SIDE = 0; // Xiangqi

    static const uint8 FIRST_PLAYER = 0; // Generic
    static const uint8 SECOND_PLAYER = 1; // Generic
    static const uint8 THIRD_PLAYER = 2; // Generic
    static const uint8 FOURTH_PLAYER = 3; // Generic

    static const uint8 CHESS_KING = 0;
    static const uint8 CHESS_QUEEN = 1;
    static const uint8 CHESS_ROOK = 2;
    static const uint8 CHESS_BISHOP = 3;
    static const uint8 CHESS_KNIGHT = 4;
    static const uint8 CHESS_PAWN = 5;

    static const uint8 SHOGI_KING = 0;
    static const uint8 SHOGI_JADE = 1;
    static const uint8 SHOGI_ROOK = 2;
    static const uint8 SHOGI_BISHOP = 3;
    static const uint8 SHOGI_GOLD = 4;
    static const uint8 SHOGI_SILVER = 5;
    static const uint8 SHOGI_KNIGHT = 6;
    static const uint8 SHOGI_LANCE = 7;
    static const uint8 SHOGI_PAWN = 8;
    static const uint8 SHOGI_PROMOTED_ROOK = 9;
    static const uint8 SHOGI_PROMOTED_BISHOP = 10;
    static const uint8 SHOGI_PROMOTED_SILVER = 11;
    static const uint8 SHOGI_PROMOTED_KNIGHT = 12;
    static const uint8 SHOGI_PROMOTED_LANCE = 13;
    static const uint8 SHOGI_PROMOTED_PAWN = 14;


};
