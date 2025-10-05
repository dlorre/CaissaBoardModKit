#include "Figurine.h"

#include "Engine/CompositeDataTable.h"

#include "Board.h"
#include "../ChessConstants.h"
#include "../UI/Piece3DStyle.h"

AFigurine::AFigurine() : Super()
{
	static ConstructorHelpers::FObjectFinder<UCompositeDataTable> Piece3DStyleObj(TEXT("/Game/DataTables/CDT_Piece3DStyle.CDT_Piece3DStyle"));
	PieceStyle = Piece3DStyleObj.Object;
}

void AFigurine::Redraw()
{
	if (pieceType == UChessConstants::PIECETYPE_NONE || color == UChessConstants::COLOR_NONE)
	{
		return;
	}
	if (IsValid(PieceStyle))
	{
		FName rowName = Board->PieceStyleRowName;
		static const FString context = TEXT("AFigurine::Redraw");
		FPiece3DStyle* style = PieceStyle->FindRow<FPiece3DStyle>(rowName, context);
		if (style != nullptr)
		{

			if (pieceIndex.Index >= 0)
			{
				auto newMesh = style->Meshes[pieceType];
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
