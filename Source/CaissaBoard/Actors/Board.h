// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/SpringArmComponent.h"
#include "CineCameraComponent.h"

#include "../Components/BoardComponent.h"

#include "../Actors/PieceIndex.h"
#include "../ChessGame/ChessSet/BoardType.h"
#include "../ChessGame/ChessSet/PieceSet.h"
#include "../UI/BoardStyle.h"
#include "../UI/PieceStyle.h"


#include "Board.generated.h"

class UCompositeDataTable;
class ABasePiece;

UCLASS()
class CAISSABOARD_API ABoard : public AActor
{
	GENERATED_BODY()

public:
	ABoard();
	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	USceneComponent* DefaultSceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UStaticMeshComponent* StaticMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UStaticMeshComponent* FirstKomadaiMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	UStaticMeshComponent* SecondKomadaiMesh;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	TObjectPtr<USpringArmComponent> SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	TObjectPtr<UCineCameraComponent> CineCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	TObjectPtr<UBoardComponent> BoardSquares;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Components)
	TObjectPtr<UDecalComponent> SquaresDecal;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = BoardSquares)
	TObjectPtr<UMaterialInstance> DecalMat;

	UPROPERTY(BlueprintReadWrite, Category = BoardSquares)
	UMaterialInstanceDynamic* SquaresMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = BoardSquares)
	TObjectPtr<UTexture2D> SquaresTexture;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = BoardSquares)
	TObjectPtr<UTexture2D> BackSquaresTexture;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Board)
	UDataTable* ChessSets;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Board)
	UDataTable* BoardTypes;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Board)
	UDataTable* PieceSets;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Board)
	UDataTable* Variants;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Board)
	UCompositeDataTable* Board2DStyles;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Board)
	UCompositeDataTable* Board3DStyles;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Pieces)
	UCompositeDataTable* Piece2DStyles;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Pieces)
	UCompositeDataTable* Piece3DStyles;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Pieces)
	bool Is3D;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = BoardSquares)
	bool bIsCaptureBoard;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = BoardSquares)
	int32 LastSquare;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = BoardSquares)
	FName VariantRowName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = BoardSquares)
	FName BoardStyleRowName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = BoardSquares)
	FName PieceStyleRowName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = BoardStyle)
	FBoardType BoardType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = BoardStyle)
	FPieceSet PieceSet;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = BoardStyle)
	FPieceStyle PieceStyle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = BoardStyle)
	FBoardStyle BoardStyle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Pieces)
	TArray<ABasePiece*> Pieces;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = BoardSquares)
	void RedrawBoard();


	UFUNCTION(BlueprintCallable, Category = Pieces)
	void AddPieces();

	void UpdateBoard();
	void UpdateBoard(const FVector2D& Size, const FVector& Extent, const FVector2D& Offset, bool bShowGrid);

	void AddPiece(int InPos, const FPieceIndex& InPieceIndex, FPieceStyle* InPieceStyle);

	UFUNCTION(BlueprintCallable, Category = BoardSquares)
	void SetBoardSide(uint8 Color);

	UFUNCTION(BlueprintCallable)
	void UpdateDecalSize();

	void ClearBoard();


protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;



	UFUNCTION(BlueprintCallable, Category = BoardSquares)
	FVector PiecePosition(int32 pos);

	UFUNCTION(BlueprintCallable, Category = BoardSquares)
	int32 AdjustPosition(int32 position);


	UFUNCTION(BlueprintCallable, Category = BoardSquares)
	void UpdateBoardSide();


private:
	uint8 BoardSide;
	TMap<FName, TArray<int>> Positions;
	bool PrepareUpdate();
	void ShowBoardSide();

	FPieceStyle* GetPieceStyle();


};
