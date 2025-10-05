// Copyright © 2021-2025, Dominique Lorre, All rights reserved


#include "BoardComponent.h"

#include "Components/BoxComponent.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

#include "../Actors/Board.h"
#include "../Subsystems/ModTestingSubsystem.h"

#include "DrawDebugHelpers.h"


// Files = Columns = X = a-h
// Ranks = Rows = Y = 1-8

// Sets default values for this component's properties
UBoardComponent::UBoardComponent(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer),
	InvertRank(false),
	InvertFile(false),
	SwapRanksAndFiles(false),
	OwnerBoard(nullptr)
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
}


void UBoardComponent::InitGeometry(const FVector2D& Size, const FVector& Extent, const FVector2D& Offset,
                                   bool bShowGrid)
{
	ClearBoard();
	
	OwnerBoard = Cast<ABoard>(GetOwner());
	FVector Scale = OwnerBoard->GetActorScale3D();

	NumFiles = OwnerBoard->BoardType.NumFiles;
	NumRanks = OwnerBoard->BoardType.NumRanks;

	FBox BoundingBox = OwnerBoard->StaticMesh->Bounds.GetBox();
	FVector2D MeshBounds = FVector2D(BoundingBox.Max - BoundingBox.Min) / FVector2D(Scale.X, Scale.Y);
	FVector2D CenterBounds = FVector2D(MeshBounds.X / 2.0, MeshBounds.Y / 2.0);

	FVector2D SquareOffset = Offset + FVector2D(0.5, 0.5);
	FVector2D SquareSize = MeshBounds * Size;

	for (int i = 0; i <= OwnerBoard->LastSquare; i++)
	{
		auto PX = i % NumFiles;
		auto PY = i / NumFiles;

		if (SwapRanksAndFiles)
		{
			int Temp;
			Temp = PX;
			PX = PY;
			PY = Temp;
		}

		if ((InvertRank && !SwapRanksAndFiles) || (InvertFile && SwapRanksAndFiles))
		{
			PY = (NumRanks - 1) - PY;
		}
		if ((InvertFile && !SwapRanksAndFiles) || (InvertRank && SwapRanksAndFiles))
		{
			PX = (NumFiles - 1) - PX;
		}

		
		FVector GridPosition = FVector(
			SquareSize.X * (PX + SquareOffset.X) - CenterBounds.X,
			SquareSize.Y * (PY + SquareOffset.Y) - CenterBounds.Y,
			0);
		FString SquareName = TEXT("");
		SquareName.AppendChar(PX + TEXT('a'));
		SquareName.Append(FString::FromInt(PY + 1));

		const FName Name = MakeUniqueObjectName(this, UBoxComponent::StaticClass(),
												*FString::Printf(TEXT("Square %s"), *SquareName));

		UBoxComponent* BoxComponent = NewObject<UBoxComponent>(this, Name, RF_Transactional);

		BoxComponent->SetupAttachment(this);
		if (!BoxComponent->IsRegistered())
		{
			BoxComponent->SetNetAddressable();
			BoxComponent->RegisterComponent();
		}

		static const FName CollisionProfile = TEXT("Clickable");

		if (bShowGrid)
		{
			BoxComponent->SetVisibleFlag(true);
			BoxComponent->SetVisibility(true);
			BoxComponent->SetHiddenInGame(false);
			BoxComponent->SetLineThickness(0.5f);
			BoxComponent->ShapeColor = FColor::Yellow;
		}
		

		BoxComponent->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
		BoxComponent->SetBoxExtent(Extent);
		BoxComponent->SetRelativeLocation(GridPosition);
		BoxComponent->SetCollisionProfileName(CollisionProfile);
		BoxComponent->SetGenerateOverlapEvents(false);
		BoxComponent->UpdateBounds();
		Squares.Add(BoxComponent);
		SquareCenters.Add(BoxComponent->GetRelativeLocation());
	}
}

// Called when the game starts
void UBoardComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UBoardComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClearBoard();
	Super::EndPlay(EndPlayReason);
}


void UBoardComponent::ClearBoard()
{
	auto children = GetAttachChildren();
	const FDetachmentTransformRules DetachRules(EDetachmentRule::KeepWorld, false);
	for (auto child : children)
	{
		if (IsValid(child))
		{
			child->DetachFromComponent(DetachRules);
			child->DestroyComponent(false);
		}
	}
	children = GetAttachChildren();
	Squares.Empty();
	SquareCenters.Empty();
}


// Called every frame
void UBoardComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
