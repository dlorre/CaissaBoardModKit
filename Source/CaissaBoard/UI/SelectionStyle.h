// Copyright © 2021-2025, Dominique Lorre, All rights reserved

#pragma once

#include "CoreMinimal.h"

/**
  *
  */
UENUM(BlueprintType)
enum class ESelectionStyle : uint8 {
    SEL_Glass UMETA(DisplayName = "Glass"),
    SEL_Outline UMETA(DisplayName = "Outline"),
    SEL_HighlightSquare UMETA(DisplayName = "Highlight Square")
};