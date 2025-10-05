#pragma once

#include "CoreMinimal.h"
#include "EditorSubsystem.h"


#include "ModPakSubsystem.generated.h"

class UEditorUtilityWidget;
class UEditorUtilityWidgetBlueprint;

/**
 *
 */
UCLASS()
class UModPakSubsystem : public UEditorSubsystem
{
	GENERATED_BODY()
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// Properties

	UPROPERTY(BlueprintReadOnly, Category = ModPak)
	TMap<int, FString> ModsMap;

	UPROPERTY(BlueprintReadOnly, Category = ModPak)
	TObjectPtr<UEditorUtilityWidget> CurrentEditorUtilityWidget;

	UPROPERTY(BlueprintReadOnly, Category = ModPak)
	FName CurrentEditorUtilityWidgetTabId;

	// Delegates


	// UFunctions

	UFUNCTION(BlueprintCallable, Category = ModPak)
	void AddMod(int ChunkId, const FString& ModName);

	UFUNCTION(BlueprintCallable, Category = ModPak)
	int32 GetModChunkId(const FString& ModName);


	UFUNCTION(BlueprintCallable, Category=ModPak)
	void SpawnAndRegisterTab(UEditorUtilityWidgetBlueprint* Blueprint);

	UFUNCTION(BlueprintCallable, Category = ModPak)
	void CloseAndUnregisterCurrentTab();




private:
	bool bInitialized = false;

};

