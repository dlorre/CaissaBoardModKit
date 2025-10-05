#pragma once

#if WITH_EDITOR
#include "CoreMinimal.h"
#include "EditorSubsystem.h"

#include "../CaissaBoard/UI/Board2DStyle.h"
#include "../CaissaBoard/UI/Board3DStyle.h"
#include "../CaissaBoard/UI/Piece2DStyle.h"
#include "../CaissaBoard/UI/Piece3DStyle.h"


#include "StyleDataTableSubsystem.generated.h"

class UEditorUtilityWidget;
class UEditorUtilityWidgetBlueprint;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAddBoard2DStyleDelegate, const FName&, rowName, const FBoard2DStyle&, style);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAddBoard3DStyleDelegate, const FName&, rowName, const FBoard3DStyle&, style);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAddPiece2DStyleDelegate, const FName&, rowName, const FPiece2DStyle&, style);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAddPiece3DStyleDelegate, const FName&, rowName, const FPiece3DStyle&, style);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAddLevelDelegate, const FName&, rowName, const FPiece3DStyle&, style);

/**
 *
 */
UCLASS()
class UStyleDataTableSubsystem : public UEditorSubsystem

{
	GENERATED_BODY()
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// Properties

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = StyleDataTable)
	FName BoardType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = StyleDataTable)
	FName PieceSet;

	// Delegates


	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = StyleDataTable)
	FAddBoard2DStyleDelegate OnAddBoard2DStyleDelegate;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = StyleDataTable)
	FAddBoard3DStyleDelegate OnAddBoard3DStyleDelegate;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = StyleDataTable)
	FAddPiece2DStyleDelegate OnAddPiece2DStyleDelegate;

	UPROPERTY(BlueprintAssignable, BlueprintCallable, Category = StyleDataTable)
	FAddPiece3DStyleDelegate OnAddPiece3DStyleDelegate;

	// Functions

	UFUNCTION(BlueprintCallable, Category = StyleDataTable)
	void AddBoard2DStyle(const FName& RowName, const FBoard2DStyle& Style);
	UFUNCTION(BlueprintCallable, Category = StyleDataTable)
	void AddBoard3DStyle(const FName& RowName, const FBoard3DStyle& Style);
	UFUNCTION(BlueprintCallable, Category = StyleDataTable)
	void AddPiece2DStyle(const FName& RowName, const FPiece2DStyle& Style);
	UFUNCTION(BlueprintCallable, Category = StyleDataTable)
	void AddPiece3DStyle(const FName& RowName, const FPiece3DStyle& Style);


private:
	bool bInitialized = false;

	UDataTable* FindOrCreateDataTable(const FString& Root, UScriptStruct* TableStruct);

};

#endif