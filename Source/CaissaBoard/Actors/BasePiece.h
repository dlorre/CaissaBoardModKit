// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "PieceIndex.h"

#include "BasePiece.generated.h"

class ABoard;
class UCompositeDataTable;

UCLASS()
class CAISSABOARD_API ABasePiece : public AActor
{
	GENERATED_BODY()
public:
	ABasePiece();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* StaticMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Pieces)
	UCompositeDataTable* PieceSet;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Pieces)
	UCompositeDataTable* PieceStyle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Appearance)
	UMaterialInterface* CurrentMaterial;

	uint8 GetPieceType() const;
	void SetPieceType(const uint8 value);

	uint8 GetPieceColor() const;
	void SetPieceColor(const uint8 value);

	void SetPieceIndex(const FPieceIndex& value);

	int32 GetPosition() const;
	void SetPosition(const int32 value);
	void SetDestination(const FVector& value);

	void DestroyActor();

	AActor* Clone();

	void SetBoard(ABoard* board);
	ABoard* GetBoard();

	virtual void Redraw() {};

protected:
	int32 position;
	uint8 color;
	uint8 pieceType;
	FVector destination;
	FPieceIndex pieceIndex;

	UPROPERTY()
	TObjectPtr<ABoard> Board;
};