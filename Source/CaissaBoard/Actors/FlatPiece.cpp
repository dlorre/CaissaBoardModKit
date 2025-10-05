#include "FlatPiece.h"

#include "Engine/CompositeDataTable.h"


#include "../ChessConstants.h"

#include "Board.h"

#include "../UI/Piece2DStyle.h"

AFlatPiece::AFlatPiece() : Super()
{
	static ConstructorHelpers::FObjectFinder<UCompositeDataTable> Piece2DStyleObj(TEXT("/Game/DataTables/CDT_Piece2DStyle.CDT_Piece2DStyle"));
	PieceStyle = Piece2DStyleObj.Object;
}

void AFlatPiece::Redraw()
{
	UE_LOG(LogTemp, Display, TEXT("redraw piece %d"), pieceIndex.Index);
	if (pieceIndex.PieceType == UChessConstants::PIECETYPE_NONE || pieceIndex.Color == UChessConstants::COLOR_NONE)
	{
		return;
	}
	check(IsValid(PieceStyle));
	if (IsValid(PieceStyle))
	{
		FName rowName = Board->PieceStyleRowName;
		static const FString context = TEXT("AFlatPiece::Redraw");
		FPiece2DStyle* style = PieceStyle->FindRow<FPiece2DStyle>(rowName, context);

		UE_LOG(LogTemp, Display, TEXT("row name=%s"), *rowName.ToString());
		if (style != nullptr)
		{
			if (pieceIndex.Index >= 0)
			{
				auto newMesh = style->Mesh;
				if (IsValid(newMesh))
				{
					StaticMesh->SetStaticMesh(newMesh);
					StaticMesh->SetRelativeScale3D(style->Scale);

					auto newMat = style->Materials[pieceIndex.Index];
					if (IsValid(newMat))
					{
						CurrentMaterial = newMat;
						StaticMesh->SetMaterial(0, newMat);
					}
					else {
						UE_LOG(LogTemp, Error, TEXT("mat %d is invalid"), pieceIndex.Index);
					}
				}
				else {
					UE_LOG(LogTemp, Error, TEXT("mesh %d is invalid"), pieceType);
				}

			}
		}
	}
}

