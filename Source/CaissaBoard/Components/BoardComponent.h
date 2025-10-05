// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"

#include "../UI/BoardStyle.h"

#include "BoardComponent.generated.h"


class UBoxComponent;
class ABoard;


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class CAISSABOARD_API UBoardComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UBoardComponent(const FObjectInitializer& ObjectInitializer);

	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Square)
	bool InvertRank;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Square)
	bool InvertFile;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Square)
	bool SwapRanksAndFiles;

	UPROPERTY(BlueprintReadOnly)
	TArray<FVector> SquareCenters;

	void InitGeometry(const FVector2D& Size, const FVector& Extent, const FVector2D& Offset, bool bShowGrid);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	ABoard* OwnerBoard;
	TArray<UBoxComponent*> Squares;
	int NumFiles;
	int NumRanks;

	void ClearBoard();
};
