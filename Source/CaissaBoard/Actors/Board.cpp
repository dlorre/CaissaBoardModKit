#include "Board.h"

#include "Components/DecalComponent.h"
#include "Engine/CompositeDataTable.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceConstant.h"


#include "../Subsystems/ModTestingSubsystem.h"

#include "Figurine.h"
#include "FlatPiece.h"

#include "../ChessConstants.h"
#include "../ChessGame/SimpleVariant.h"

#include "../ChessGame/ChessSet/PieceSet.h"

ABoard::ABoard()
{
	static ConstructorHelpers::FObjectFinder<UDataTable> PieceSetObj(TEXT("/Game/DataTables/DT_PieceSet.DT_PieceSet"));
	static ConstructorHelpers::FObjectFinder<UDataTable> VariantsObj(TEXT("/Game/DataTables/DT_Variants.DT_Variants"));
	static ConstructorHelpers::FObjectFinder<UCompositeDataTable> Board2DStylesObj(TEXT("/Game/DataTables/CDT_Board2DStyle.CDT_Board2DStyle"));
	static ConstructorHelpers::FObjectFinder<UCompositeDataTable> Board3DStylesObj(TEXT("/Game/DataTables/CDT_Board3DStyle.CDT_Board3DStyle"));
	static ConstructorHelpers::FObjectFinder<UCompositeDataTable> Piece2DStylesObj(TEXT("/Game/DataTables/CDT_Piece2DStyle.CDT_Piece2DStyle"));
	static ConstructorHelpers::FObjectFinder<UCompositeDataTable> Piece3DStylesObj(TEXT("/Game/DataTables/CDT_Piece3DStyle.CDT_Piece3DStyle"));

	static ConstructorHelpers::FObjectFinder<UMaterialInstanceConstant> SquaresDecalObj(TEXT("/Game/Boards/MI_SquaresDecal.MI_SquaresDecal"));

	Is3D = false;
	LastSquare = 63;


	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;


	DecalMat = SquaresDecalObj.Object;

	Board2DStyles = Board2DStylesObj.Object;
	Board3DStyles = Board3DStylesObj.Object;
	Piece2DStyles = Piece2DStylesObj.Object;
	Piece3DStyles = Piece3DStylesObj.Object;
	PieceSets = PieceSetObj.Object;
	Variants = VariantsObj.Object;


	DefaultSceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("DefaultSceneRoot"));
	RootComponent = DefaultSceneRoot;

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	StaticMesh->Mobility = EComponentMobility::Movable;
	StaticMesh->SetGenerateOverlapEvents(false);
	StaticMesh->bUseDefaultCollision = true;
	StaticMesh->bDisallowNanite = true;
	StaticMesh->SetCustomDepthStencilValue(1);

	StaticMesh->AttachToComponent(DefaultSceneRoot, FAttachmentTransformRules::KeepRelativeTransform);


	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->AttachToComponent(DefaultSceneRoot, FAttachmentTransformRules::KeepRelativeTransform);
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = true;
	SpringArm->bEnableCameraRotationLag = true;
	SpringArm->TargetArmLength = 0;

	CineCamera = CreateDefaultSubobject<UCineCameraComponent>(TEXT("CineCamera"));
	CineCamera->AttachToComponent(SpringArm, FAttachmentTransformRules::KeepRelativeTransform);

	BoardSquares = CreateDefaultSubobject<UBoardComponent>(TEXT("Board"));
	BoardSquares->AttachToComponent(DefaultSceneRoot, FAttachmentTransformRules::KeepRelativeTransform);

	SquaresDecal = CreateDefaultSubobject<UDecalComponent>(TEXT("SquaresDecal"));
	SquaresDecal->AttachToComponent(DefaultSceneRoot, FAttachmentTransformRules::KeepRelativeTransform);
	SquaresDecal->DecalSize = FVector(4, 95, 95);


}

void ABoard::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	SquaresMaterial = UMaterialInstanceDynamic::Create(DecalMat, this);
	SquaresDecal->SetDecalMaterial(SquaresMaterial);
}


void ABoard::BeginPlay()
{
	Super::BeginPlay();
	UpdateBoard();
}

void ABoard::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}


void ABoard::RedrawBoard_Implementation()
{
}


void ABoard::AddPieces()
{
	static const FString context = TEXT("ABoard::AddPieces");

	FPieceStyle* pieceStyle = GetPieceStyle();

	if (pieceStyle == nullptr)
	{
		return;
	}
	UE_LOG(LogTemp, Display, TEXT("variant -> %s"), *VariantRowName.ToString());
	auto variant = Variants->FindRow<FSimpleVariant>(VariantRowName, context);

	if (variant != nullptr)
	{
		auto positions = variant->Positions;

		UE_LOG(LogTemp, Display, TEXT("positions -> %d"), positions.Num());


		auto pieceRow = PieceSets->FindRow<FPieceSet>(variant->PieceSet, context);
		if (pieceRow != nullptr)
		{
			int numPositions = positions.Num();
			for (int i = 0; i < numPositions; i++)
			{
				UE_LOG(LogTemp, Display, TEXT("pos %d ->%d"), i, positions[i]);
				int indPos = positions[i];
				if (indPos >= 0)
				{
					auto entry = pieceRow->PieceIndices[indPos];
					AddPiece(i, entry, pieceStyle);
				}
			}

		}
	}
}




bool ABoard::PrepareUpdate()
{
	static const FString ContextString = TEXT("ABoard::PrepareUpdate");
	UModTestingSubsystem* ModTestingSubsystem = UGameInstance::GetSubsystem<UModTestingSubsystem>(GetGameInstance());

	check(IsValid(this));
	check(IsValid(GetGameInstance()));
	check(IsValid(ModTestingSubsystem));

	ClearBoard();

	VariantRowName = ModTestingSubsystem->GetVariant();

	BoardStyleRowName = ModTestingSubsystem->GetBoardStyle();
	PieceStyleRowName = ModTestingSubsystem->GetPieceStyle();

	UE_LOG(LogTemp, Display, TEXT("variant %s, board style %s, piece style %s"),
		*VariantRowName.ToString(), *BoardStyleRowName.ToString(), *PieceStyleRowName.ToString());


	FBoardStyle* BoardStylePtr = nullptr;

	if (Is3D)
	{
		BoardStylePtr  = Board3DStyles->FindRow<FBoardStyle>(BoardStyleRowName, ContextString);
	}
	else
	{
		BoardStylePtr = Board2DStyles->FindRow<FBoardStyle>(BoardStyleRowName, ContextString);
	}

	if (BoardStylePtr == nullptr)
	{
		UE_LOG(LogTemp, Display, TEXT("board style %s not found"), *BoardStyleRowName.ToString());
		return false;
	}
	BoardStyle = *BoardStylePtr;

	FBoardType* BoardTypePtr = BoardTypes->FindRow<FBoardType>(BoardStyle.BoardType, ContextString);
	if (BoardTypePtr == nullptr)
	{
		UE_LOG(LogTemp, Display, TEXT("board type %s not found"), *BoardStyle.BoardType.ToString());
		return false;
	
	}
	BoardType = *BoardTypePtr;

	LastSquare = BoardType.NumFiles * BoardType.NumRanks - 1;
	Pieces.Init(nullptr, LastSquare + 1);
	return true;
}

void ABoard::UpdateBoard()
{
	if (PrepareUpdate())
	{
		BoardSquares->InitGeometry(BoardStyle.SquareSize, BoardStyle.SquareExtent, BoardStyle.SquareOffset, false);
		RedrawBoard();
		AddPieces();
	}
}

void ABoard::UpdateBoard(const FVector2D& Size, const FVector& Extent, const FVector2D& Offset, bool bShowGrid)
{
	if (PrepareUpdate())
	{
		BoardSquares->InitGeometry(Size, Extent, Offset, bShowGrid);
		RedrawBoard();
		AddPieces();
	}
}

void ABoard::UpdateBoardSide()
{
	static const FName TextureParamName = FName(TEXT("Texture"));

	ShowBoardSide();
	switch (BoardSide)
	{
	case UChessConstants::COLOR_WHITE:
		SquaresMaterial->SetTextureParameterValue(TextureParamName, SquaresTexture);
		break;
	case UChessConstants::COLOR_BLACK:
		SquaresMaterial->SetTextureParameterValue(TextureParamName, BackSquaresTexture);
		break;
	}
}



void ABoard::ShowBoardSide()
{

	FVector location = GetActorTransform().GetLocation();

	int numPieces = Pieces.Num();
	FPieceStyle* pieceStyle = GetPieceStyle();

	for (int pos = 0; pos < numPieces; pos++)
	{
		ABasePiece* pieceActor = Pieces[pos];
		if (IsValid(pieceActor))
		{

			FVector position = PiecePosition(pos) + pieceStyle->Offset;

			pieceActor->SetDestination(position);
		}
	}
}

FPieceStyle* ABoard::GetPieceStyle()
{
	static const FString context = TEXT("ABoard::GetPieceStyle");

	FPieceStyle* pieceStyle;
	if (Is3D)
	{
		pieceStyle = Piece3DStyles->FindRow<FPieceStyle>(PieceStyleRowName, context);
	}
	else
	{
		pieceStyle = Piece2DStyles->FindRow<FPieceStyle>(PieceStyleRowName, context);
	}
	return pieceStyle;
}


void ABoard::AddPiece(int InPos, const FPieceIndex& InPieceIndex, FPieceStyle* InPieceStyle)
{
	ABasePiece* PieceActor = nullptr;
	FVector Location = GetActorTransform().GetLocation();
	FRotator PieceRotation;

	int Color = InPieceIndex.Color;
	int Type = InPieceIndex.PieceType;

	UE_LOG(LogTemp, Display, TEXT("add piece type=%d, color=%d at %d"), int(Type), int(Color), InPos);

	auto ActorClass = Is3D ? AFigurine::StaticClass() : AFlatPiece::StaticClass();
	if (ActorClass != nullptr)
	{
		auto origin = StaticMesh->Bounds.Origin;
		auto boxExtent = StaticMesh->Bounds.BoxExtent;

		FVector Scale = InPieceStyle->Scale;
		FVector Position = PiecePosition(InPos) + InPieceStyle->Offset;


		PieceRotation = InPieceStyle->Rotation;

		FTransform Transform = FTransform(PieceRotation, Position, Scale);
		FActorSpawnParameters Params;

		PieceActor = GetWorld()->SpawnActor<ABasePiece>(ActorClass, Transform, Params);
		PieceActor->AttachToActor(this, FAttachmentTransformRules::KeepRelativeTransform);

		Pieces[InPos] = PieceActor;

		if (IsValid(PieceActor))
		{
			PieceActor->SetBoard(this);
			PieceActor->SetPosition(InPos);
			PieceActor->SetPieceType(Type);
			PieceActor->SetPieceColor(Color);
			PieceActor->SetPieceIndex(InPieceIndex);
		}
	}
}

void ABoard::SetBoardSide(uint8 Color)
{
	BoardSide = Color;
	UpdateBoardSide();
}

void ABoard::UpdateDecalSize()
{	
	SquaresDecal->DecalSize = StaticMesh->Bounds.BoxExtent;
}

FVector ABoard::PiecePosition(int32 pos)
{
	return BoardSquares->SquareCenters[AdjustPosition(pos)];
}

int32 ABoard::AdjustPosition(int32 position)
{
	return BoardSide == UChessConstants::COLOR_WHITE ? position : LastSquare - position;
}

void ABoard::ClearBoard()
{
	int numPieces = Pieces.Num();

	UE_LOG(LogTemp, Display, TEXT("%d pieces to remove"), numPieces);

	for (int pos = 0; pos < numPieces; pos++)
	{
		AActor* pieceActor = Pieces[pos];
		if (IsValid(pieceActor))
		{
			pieceActor->Destroy();
			Pieces[pos] = nullptr;
		}
	}
}

