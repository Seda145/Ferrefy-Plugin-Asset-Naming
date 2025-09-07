/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#pragma once

#include "CoreMinimal.h"
#include "EditorSubsystem.h"
#include "IAssetTools.h"

#include "AssetNamingPluginSubsystem.generated.h"


UCLASS()
class ASSETNAMINGPLUGIN_API UAssetNamingPluginSubsystem : public UEditorSubsystem {
	GENERATED_BODY()

private:

protected:

public:

private:

	// Validation

	TArray<UObject*> GetSupportedAssetObjects(const TArray<FAssetData>& InAssetData) const;

	TArray<UObject*> GetSupportedObjects(const TArray<UObject*>& InObjects) const;

	bool IsSupportedObject(const UObject* InObject) const;

	bool FindStylePrefixAndSuffixForObject(const UObject* InObject, FString& OutPrefix, FString& OutSuffix) const;

	void RenameObject(UObject* InObject, const FString& InNewName) const;

	void ApplyNamingStyles(TArray<UObject*> InObjects) const;

	void ApplyNamingStyle(UObject* InObject) const;

	void RemoveStylePrefixes(TArray<UObject*> InObjects) const;

	void RemoveStylePrefix(UObject* InObject) const;

	void RemoveStyleSuffixes(TArray<UObject*> InObjects) const;

	void RemoveStyleSuffix(UObject* InObject) const;

	void RemoveNamingStyles(TArray<UObject*> InObjects) const;

	void RemoveNamingStyle(UObject* InObject) const;

	void RemoveUnderscorePrefixes(TArray<UObject*> InObjects) const;

	void RemoveUnderscorePrefix(UObject* InObject) const;

	void RemoveUnderscoreSuffixes(TArray<UObject*> InObjects) const;

	void RemoveUnderscoreSuffix(UObject* InObject) const;
	
protected:

public:

	// Setup

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

};

