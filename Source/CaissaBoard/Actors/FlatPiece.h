// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"


#include "GameFramework/Actor.h"

#include "BasePiece.h"

#include "FlatPiece.generated.h"

class ABoard;
class UBoardContext;
class UCommonUserWidget;


UCLASS()
class CAISSABOARD_API AFlatPiece : public ABasePiece
{
	GENERATED_BODY()
public:
	// Sets default values for this actor's properties
	AFlatPiece();

	virtual void Redraw() override;
};
