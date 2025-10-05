// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"

#include "GameFramework/Actor.h"

#include "BasePiece.h"

#include "Figurine.generated.h"

class ABoard;


UCLASS()
class CAISSABOARD_API AFigurine : public ABasePiece
{
	GENERATED_BODY()
public:
	// Sets default values for this actor's properties
	AFigurine();

	virtual void Redraw() override;



};
