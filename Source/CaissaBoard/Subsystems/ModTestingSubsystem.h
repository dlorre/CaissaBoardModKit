#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"

#include "ModTestingSubsystem.generated.h"

class ABoard;
class ULevelStreamingDynamic;
class UCompositeDataTable;
class UStyleSettings;

/**
 *
 */
UCLASS()
class CAISSABOARD_API UModTestingSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:

    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UPROPERTY(BlueprintReadWrite, Category = "Mod Testing")
    TObjectPtr<ABoard> Board2D;

    UPROPERTY(BlueprintReadWrite, Category = "Mod Testing")
    TObjectPtr<ABoard> Board3D;

    UPROPERTY(BlueprintReadOnly, Category = "Mod Testing")
    TObjectPtr<ULevelStreamingDynamic> CurrentMap;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mod Testing")
    UCompositeDataTable* Board2DStyles;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mod Testing")
    UCompositeDataTable* Board3DStyles;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mod Testing")
    UCompositeDataTable* Piece2DStyles;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mod Testing")
    UCompositeDataTable* Piece3DStyles;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mod Testing")
    UCompositeDataTable* BoardMapStyles;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mod Testing")
    bool bFreeCamera;


    UFUNCTION(BlueprintCallable, Category = "Mod Testing")
    void UpdateBoard();


    UFUNCTION(BlueprintCallable, Category = "Mod Testing")
    void UpdateBoard2D();

    UFUNCTION(BlueprintCallable, Category = "Mod Testing")
    void UpdateBoard3D();


    UFUNCTION(BlueprintPure, Category = "Mod Testing")
    FName GetBoardStyle()
    {
        return Display3D ? BoardStyle3D : BoardStyle2D;
    }

    UFUNCTION(BlueprintPure, Category = "Mod Testing")
    FName GetPieceStyle()
    {
        return Display3D ? PieceStyle3D : PieceStyle2D;
    }

    UFUNCTION(BlueprintGetter)
    FName GetVariant() const { return Variant; }

    UFUNCTION(BlueprintSetter)
    void SetVariant(const FName& Value) { Variant = Value; DefaultStyles(); }

    UFUNCTION(BlueprintGetter)
    FName GetBoardStyle2D() const { return BoardStyle2D; }

    UFUNCTION(BlueprintSetter)
    void SetBoardStyle2D(const FName& Value) { BoardStyle2D = Value; }

    UFUNCTION(BlueprintGetter)
    FName GetPieceStyle2D() const { return PieceStyle2D; }

    UFUNCTION(BlueprintSetter)
    void SetPieceStyle2D(const FName& Value) { PieceStyle2D = Value; }

    UFUNCTION(BlueprintGetter)
    FName GetBoardStyle3D() const { return BoardStyle3D; }

    UFUNCTION(BlueprintSetter)
    void SetBoardStyle3D(const FName& Value) { BoardStyle3D = Value; }

    UFUNCTION(BlueprintGetter)
    FName GetPieceStyle3D() const { return PieceStyle3D; }

    UFUNCTION(BlueprintSetter)
    void SetPieceStyle3D(const FName& Value) { PieceStyle3D = Value; }

    UFUNCTION(BlueprintGetter)
    bool GetDisplay3D() const { return Display3D; }

    UFUNCTION(BlueprintSetter)
    void SetDisplay3D(bool value) { Display3D = value; }

    UFUNCTION(BlueprintGetter)
    uint8 GetBoardSide() const { return BoardSide; }

    UFUNCTION(BlueprintSetter)
    void SetBoardSide(uint8 Color);

    UFUNCTION(BlueprintCallable)
    bool ToggleDisplay();

    UFUNCTION(BlueprintCallable)
    bool ToggleBoardSide();

    UFUNCTION(BlueprintCallable)
    void AddSublevel(TSoftObjectPtr<UWorld> World);

    UFUNCTION(BlueprintCallable)
    void UpdateGeometry(const FVector2D& Size, const FVector& Extent, const FVector2D& Offset, bool bShowGrid);

    UFUNCTION(BlueprintCallable)
    void ToggleCamera(APlayerController* PlayerController);

    UFUNCTION(BlueprintCallable)
    void SetCamera(APlayerController* PlayerController);

    UFUNCTION(BlueprintCallable)
    void LocateTables();

private:


    UPROPERTY(VisibleAnywhere, BlueprintGetter = "GetVariant", BlueprintSetter = "SetVariant", Category = "Mod Testing")
    FName Variant;

    UPROPERTY(VisibleAnywhere, BlueprintGetter = "GetBoardStyle2D", BlueprintSetter = "SetBoardStyle2D", Category = "Mod Testing")
    FName BoardStyle2D;


    UPROPERTY(VisibleAnywhere, BlueprintGetter = "GetPieceStyle2D", BlueprintSetter = "SetPieceStyle2D", Category = "Mod Testing")
    FName PieceStyle2D;

    UPROPERTY(VisibleAnywhere, BlueprintGetter = "GetBoardStyle3D", BlueprintSetter = "SetBoardStyle3D", Category = "Mod Testing")
    FName BoardStyle3D;


    UPROPERTY(VisibleAnywhere, BlueprintGetter = "GetPieceStyle3D", BlueprintSetter = "SetPieceStyle3D", Category = "Mod Testing")
    FName PieceStyle3D;

    UPROPERTY(VisibleAnywhere, BlueprintGetter = "GetDisplay3D", BlueprintSetter = "SetDisplay3D", Category = "Mod Testing")
    bool Display3D;

    UPROPERTY(VisibleAnywhere, BlueprintGetter = "GetBoardSide", BlueprintSetter = "SetBoardSide", Category = "Mod Testing")
    uint8 BoardSide;

    UPROPERTY()
    TObjectPtr<const UStyleSettings> StyleSettings;

    UPROPERTY()
    TObjectPtr<AActor> DefaultViewTarget;

    UFUNCTION()
    void OnSublevelLoaded(TSoftObjectPtr<UWorld> LoadedWorld);

    void DefaultStyles();

    void FinalizeLoad(UWorld* SublevelWorld);

    UFUNCTION()
    void CurrentMapLevelLoaded();
    ABoard* SpawnBoard(ULevel* Level, TSubclassOf<ABoard> BoardClass);
};