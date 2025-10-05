// Copyright © 2021-2025, Dominique Lorre, All rights reserved


#include "BasePiece.h"
#include "../ChessConstants.h"

#include "Board.h"


ABasePiece::ABasePiece() : Super(), position(-1), color(UChessConstants::COLOR_NONE), pieceType(UChessConstants::PIECETYPE_NONE)
{
	static const FName CollisionProfile = TEXT("ClickableDynamic");

	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetCollisionProfileName(CollisionProfile);
	StaticMesh->Mobility = EComponentMobility::Movable;
	StaticMesh->SetGenerateOverlapEvents(false);
	StaticMesh->bUseDefaultCollision = true;
	StaticMesh->bDisallowNanite = false;
	StaticMesh->SetCustomDepthStencilValue(1);
	SetRootComponent(StaticMesh);


	CurrentMaterial = StaticMesh->GetMaterial(0);

}



int32 ABasePiece::GetPosition() const
{
	return position;
}


void ABasePiece::SetPosition(const int32 value)
{
	position = value;
}

void ABasePiece::SetDestination(const FVector& value)
{	
	SetActorRelativeLocation(value);
}


void ABasePiece::DestroyActor()
{
	Destroy();
}

AActor* ABasePiece::Clone()
{
	FActorSpawnParameters params;
	params.Template = this;

	AActor* const SpawnedActor = GetWorld()->SpawnActor<AActor>(GetClass(), params);
	return SpawnedActor;
}


void ABasePiece::SetBoard(ABoard* board)
{
	check(IsValid(board));
	Board = board;
}

ABoard* ABasePiece::GetBoard()
{
	return Board;
}

uint8 ABasePiece::GetPieceType() const
{
	return pieceType;
}

void ABasePiece::SetPieceType(const uint8 value)
{
	if (pieceType != value)
	{
		pieceType = value;
	}
}

uint8 ABasePiece::GetPieceColor() const
{
	return color;
}

void ABasePiece::SetPieceColor(const uint8 value)
{
	if (color != value)
	{
		color = value;
	}
}

void ABasePiece::SetPieceIndex(const FPieceIndex& value)
{
	if (value != pieceIndex)
	{
		pieceIndex = value;
		Redraw();
	}
}
