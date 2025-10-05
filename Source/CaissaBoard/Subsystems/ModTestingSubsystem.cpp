#include "ModTestingSubsystem.h"

#include "Engine/AssetManager.h"
#include "Engine/LevelStreamingDynamic.h"
#include "Engine/StreamableManager.h"

#include "Engine/CompositeDataTable.h"

#include "Kismet/GameplayStatics.h"

#include "../ChessConstants.h"
#include "../Actors/Board.h"
#include "../StyleSettings.h"
#include "Engine/TargetPoint.h"


void UModTestingSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	StyleSettings = GetDefault<UStyleSettings>();

	DefaultStyles();
	Display3D = false;
	CurrentMap = nullptr;
	bFreeCamera = true;

	Board2DStyles = StyleSettings->Board2DStylePath.LoadSynchronous();
	Board3DStyles = StyleSettings->Board3DStylePath.LoadSynchronous();
	Piece2DStyles = StyleSettings->Piece2DStylePath.LoadSynchronous();
	Piece3DStyles = StyleSettings->Piece3DStylePath.LoadSynchronous();
	BoardMapStyles = StyleSettings->BoardMapStylePath.LoadSynchronous();
}

void UModTestingSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UModTestingSubsystem::UpdateBoard()
{
	if (Display3D)
	{
		UpdateBoard3D();
	}
	else
	{
		UpdateBoard2D();
	}
}

void UModTestingSubsystem::UpdateBoard2D()
{
	if (IsValid(Board2D))
	{
		Board2D->UpdateBoard();
	}
}

void UModTestingSubsystem::UpdateBoard3D()
{
	if (IsValid(Board3D))
	{
		Board3D->UpdateBoard();
	}
}

void UModTestingSubsystem::SetBoardSide(uint8 Color)
{
	BoardSide = Color;
	if (IsValid(Board2D))
	{
		Board2D->SetBoardSide(Color);
	}
	if (IsValid(Board3D))
	{
		Board3D->SetBoardSide(Color);
	}
}

bool UModTestingSubsystem::ToggleDisplay()
{
	Display3D = !Display3D;
	return Display3D;
}

bool UModTestingSubsystem::ToggleBoardSide()
{
	SetBoardSide(
		BoardSide == UChessConstants::COLOR_WHITE ? UChessConstants::COLOR_BLACK : UChessConstants::COLOR_WHITE);
	return BoardSide == UChessConstants::COLOR_WHITE;
}

void UModTestingSubsystem::AddSublevel(TSoftObjectPtr<UWorld> WorldToLoad)
{
	UWorld* CurrentWorld = GetWorld();
	if (!CurrentWorld)
	{
		UE_LOG(LogTemp, Error, TEXT("Current World is invalid."));
		return;
	}
	if (IsValid(CurrentMap) && CurrentMap->IsLevelLoaded())
	{
		if (IsValid(Board2D))
		{
			Board2D->ClearBoard();
		}
		if (IsValid(Board3D))
		{
			Board3D->ClearBoard();
		}
		CurrentMap->SetShouldBeVisible(false);
	}

	UWorld* SublevelWorld = WorldToLoad.Get();
	if (!IsValid(SublevelWorld))
	{
		// Handle the case where the level hasn't been loaded yet.
		// Asynchronous loading is highly recommended.

		FStreamableManager& Streamable = UAssetManager::GetStreamableManager();

		FStreamableDelegate OnLoadComplete;
		OnLoadComplete.BindUObject(this, &UModTestingSubsystem::OnSublevelLoaded, WorldToLoad);

		Streamable.RequestAsyncLoad(WorldToLoad.ToSoftObjectPath(), OnLoadComplete);

		UE_LOG(LogTemp, Warning, TEXT("Sublevel loading started asynchronously: %s"),
		       *WorldToLoad.ToSoftObjectPath().GetAssetPathString());

		return; // Important: Exit the function here to prevent further execution.
	}

	FinalizeLoad(SublevelWorld);

	UE_LOG(LogTemp, Warning, TEXT("Sublevel %s loaded synchronously."), *SublevelWorld->GetMapName());
}

void UModTestingSubsystem::UpdateGeometry(const FVector2D& Size, const FVector& Extent, const FVector2D& Offset,
                                          bool bShowGrid)
{
	if (Display3D)
	{
		if (IsValid(Board3D))
		{
			Board3D->UpdateBoard(Size, Extent, Offset, bShowGrid);
		}
	}
	else
	{
		if (IsValid(Board2D))
		{
			Board2D->UpdateBoard(Size, Extent, Offset, bShowGrid);
		}
	}
}

void UModTestingSubsystem::ToggleCamera(APlayerController* PlayerController)
{
	AActor* CurrentViewTarget = PlayerController->GetViewTarget();

	if (!IsValid(DefaultViewTarget))
	{
		DefaultViewTarget = CurrentViewTarget;
	}

	if (CurrentViewTarget != DefaultViewTarget)
	{
		PlayerController->SetViewTarget(DefaultViewTarget);
		bFreeCamera = true;
		FVector Start = DefaultViewTarget->GetActorLocation();
		FVector Target;
		if (Display3D && IsValid(Board3D))
		{
			Target = Board3D->GetActorLocation();
		}
		else if (IsValid(Board2D))
		{
			Target = Board2D->GetActorLocation();
		}
		else
		{
			return;
		}
		FRotator LookAtRotation = FRotationMatrix::MakeFromX(Target - Start).Rotator();
		PlayerController->SetControlRotation(LookAtRotation);
	}
	else
	{
		bFreeCamera = false;
		if (Display3D)
		{
			if (IsValid(Board3D))
			{
				PlayerController->SetViewTarget(Board3D);
			}
		}
		else
		{
			if (IsValid(Board2D))
			{
				PlayerController->SetViewTarget(Board2D);
			}
		}
	}
}


void UModTestingSubsystem::SetCamera(APlayerController* PlayerController)
{
	if (IsValid(PlayerController))
	{
		if (Display3D)
		{
			if (IsValid(Board3D))
			{
				PlayerController->SetViewTarget(Board3D);
				bFreeCamera = false;
			}
		}
		else
		{
			if (IsValid(Board2D))
			{
				PlayerController->SetViewTarget(Board2D);
				bFreeCamera = false;
			}
		}
	}
}

void UModTestingSubsystem::LocateTables()
{
	const IAssetRegistry& AssetRegistry = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry").
		Get();

	FARFilter ARFilter;
	ARFilter.ClassPaths.Add(UDataTable::StaticClass()->GetClassPathName());
	TArray<FAssetData> DataTables;

	ARFilter.bRecursiveClasses = false;
	AssetRegistry.GetAssets(ARFilter, DataTables);

	for (const FAssetData& AssetData : DataTables)
	{
		UDataTable* NewTable = LoadObject<UDataTable>(nullptr, *AssetData.GetSoftObjectPath().ToString());

		if (IsValid(NewTable))
		{
			if (NewTable->GetRowStruct() == Board2DStyles->GetRowStruct())
			{
				Board2DStyles->AddParentTable(NewTable);
			}
			else if (NewTable->GetRowStruct() == Board3DStyles->GetRowStruct())
			{
				Board3DStyles->AddParentTable(NewTable);
			}
			else if (NewTable->GetRowStruct() == Piece2DStyles->GetRowStruct())
			{
				Piece2DStyles->AddParentTable(NewTable);
			}
			else if (NewTable->GetRowStruct() == Piece3DStyles->GetRowStruct())
			{
				Piece3DStyles->AddParentTable(NewTable);
			}
			else if (NewTable->GetRowStruct() == BoardMapStyles->GetRowStruct())
			{
				BoardMapStyles->AddParentTable(NewTable);
			}
		}
	}
}

void UModTestingSubsystem::OnSublevelLoaded(TSoftObjectPtr<UWorld> LoadedWorld)
{
	UWorld* CurrentWorld = GetWorld();
	if (!CurrentWorld)
	{
		UE_LOG(LogTemp, Error, TEXT("Current World is invalid."));
		return;
	}

	if (LoadedWorld.IsValid())
	{
		UWorld* LoadedSublevel = LoadedWorld.Get();
		if (IsValid(LoadedSublevel))
		{
			LoadedSublevel->SetGameInstance(CurrentWorld->GetGameInstance());
			//LoadedSublevel->WorldType = CurrentWorld->WorldType;
			UE_LOG(LogTemp, Warning, TEXT("Sublevel %s loaded asynchronously successfully, now adding it."),
			       *LoadedSublevel->GetMapName());
			FinalizeLoad(LoadedSublevel);
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Sublevel loaded but is null."));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Sublevel failed to load asynchronously."));
	}
}

void UModTestingSubsystem::FinalizeLoad(UWorld* SublevelWorld)
{
	UWorld* CurrentWorld = GetWorld();
	if (!CurrentWorld)
	{
		UE_LOG(LogTemp, Error, TEXT("Current World is invalid."));
		return;
	}
	bool bFound = false;
	auto Levels = CurrentWorld->GetStreamingLevels();
	for (auto Level : Levels)
	{
		UE_LOG(LogTemp, Display, TEXT("level=%s/sub=%s"), *Level->GetPathName(), *SublevelWorld->GetPathName());
		if (Level->GetPathName() == SublevelWorld->GetPathName())
		{
			CurrentMap = Cast<ULevelStreamingDynamic>(Level);
			if (IsValid(CurrentMap))
			{
				bFound = true;
				break;
			}
		}
	}

	if (!bFound)
	{
		bool bSuccess;
		CurrentMap = ULevelStreamingDynamic::LoadLevelInstance(CurrentWorld, SublevelWorld->GetPathName(),
		                                                       FVector::ZeroVector, FRotator::ZeroRotator, bSuccess);
	}


	// Create a new level streaming object.

	if (!CurrentMap)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to get LevelStreaming object for: %s"), *SublevelWorld->GetMapName());
		return;
	}

	CurrentMap->SetShouldBeVisible(true);
	CurrentMap->SetShouldBeLoaded(true);
	CurrentMap->bInitiallyLoaded = true;
	CurrentMap->bInitiallyVisible = true;

	CurrentMap->OnLevelLoaded.AddUniqueDynamic(this, &UModTestingSubsystem::CurrentMapLevelLoaded);
}

void UModTestingSubsystem::CurrentMapLevelLoaded()
{
	UE_LOG(LogTemp, Display, TEXT("current map level loaded"));
	auto Level = CurrentMap->GetLoadedLevel();

	TSubclassOf<ABoard> BoardClassToSpawn = Display3D ? StyleSettings->Board3DClass : StyleSettings->Board2DClass;
	ABoard* SpawnedBoard = SpawnBoard(Level, BoardClassToSpawn);
	if (IsValid(SpawnedBoard))
	{
		if (Display3D)
		{
			Board3D = SpawnedBoard;
		}
		else
		{
			Board2D = SpawnedBoard;
		}
	}
}

ABoard* UModTestingSubsystem::SpawnBoard(ULevel* Level, TSubclassOf<ABoard> BoardClass)
{
	static const FName BoardSpawnTag = TEXT("BoardSpawn");
	static const FName BoardName = TEXT("GameBoard");

	ABoard* SpawnedBoard = nullptr;
	UWorld* World = Level->GetWorld();

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(World, 0);

	if (!IsValid(PlayerController))
	{
		UE_LOG(LogTemp, Error, TEXT("Player Controller not found"));
		return nullptr;
	}
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Name = BoardName;
	SpawnParameters.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
	SpawnParameters.OverrideLevel = Level;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;


	for (AActor* Actor : Level->Actors)
	{
		if (IsValid(Actor) && Actor->IsA(ATargetPoint::StaticClass()) && Actor->ActorHasTag(BoardSpawnTag))
		{
			const FTransform SpawnTransform = FTransform::Identity;
			UE_LOG(LogTemp, Display, TEXT("SpawnBoard: Found spawn point %s at %s"), *Actor->GetName(),
			       *SpawnTransform.GetLocation().ToString());
			SpawnedBoard = World->SpawnActor<ABoard>(BoardClass, SpawnTransform, SpawnParameters);
			SpawnedBoard->AttachToActor(Actor, FAttachmentTransformRules::KeepRelativeTransform);
			break;
		}
	}

	if (ensure(IsValid(SpawnedBoard)))
	{
		UE_LOG(LogTemp, Display, TEXT("SpawnBoard: Successfully spawned board: %s"),
		       *SpawnedBoard->GetName());
		//SetCamera(PlayerController);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SpawnBoard: Failed to spawn %s"), *BoardClass->GetName());
	}
	return SpawnedBoard;
}

void UModTestingSubsystem::DefaultStyles()
{
	BoardStyle2D = NAME_None;
	BoardStyle3D = NAME_None;
	PieceStyle2D = NAME_None;
	PieceStyle3D = NAME_None;
}
