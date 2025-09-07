/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Engine/Blueprint.h"
#include "materialshared.h"
#include "Engine/TextureDefines.h"
#include "NiagaraCommon.h"

#include "AssetNamingPluginSettings.generated.h"


// Mark this class as Transient if you need to reset changes made from the project settings back to full defaults.
UCLASS(config=Game, defaultconfig, meta = (DisplayName = "Asset Naming Plugin"))
class ASSETNAMINGPLUGIN_API UAssetNamingPluginSettings : public UDeveloperSettings {
	GENERATED_BODY()

private:

protected:

public:

	// Material Domain Naming

	/* Naming formats used with material domains. */
	UPROPERTY(config, EditAnywhere, BlueprintReadOnly, Category = "MaterialDomainNaming")
		TMap<TEnumAsByte<EMaterialDomain>, FString> MaterialDomainNaming;

	// Material Instance Domain Naming

	/* Naming formats used with material instance domains. */
	UPROPERTY(config, EditAnywhere, BlueprintReadOnly, Category = "MaterialInstanceDomainNaming")
		TMap<TEnumAsByte<EMaterialDomain>, FString> MaterialInstanceDomainNaming;

	// Texture Group Naming

	/* Naming formats used texture types. */
	UPROPERTY(config, EditAnywhere, BlueprintReadOnly, Category = "TextureGroupNaming")
		TMap<TEnumAsByte<TextureGroup>, FString> TextureGroupNaming;

	// Blueprint Type Naming

	/* Naming formats used with blueprint types. */
	UPROPERTY(config, EditAnywhere, BlueprintReadOnly, Category = "BlueprintTypeNaming")
		TMap<TEnumAsByte<EBlueprintType>, FString> BlueprintTypeNaming;

	// Animation Blueprint Type Naming

	/* Naming formats used with animation blueprint types. */
	UPROPERTY(config, EditAnywhere, BlueprintReadOnly, Category = "AnimationBlueprintTypeNaming")
		TMap<TEnumAsByte<EBlueprintType>, FString> AnimationBlueprintTypeNaming;

	// Asset Naming

	/* Classes being / inheriting from the class used as a key will be renamed to match the formatting of the value. */
	UPROPERTY(config, EditAnywhere, BlueprintReadOnly, Category = "AssetNaming")
		TMap<TSoftClassPtr<UObject>, FString> AssetNaming;

	// NiagaraScriptUsageNaming

	/* Classes being / inheriting from these classes will not be renamed to match the naming system. */
	UPROPERTY(config, EditAnywhere, BlueprintReadOnly, Category = "NiagaraScriptUsageNaming")
		TMap<ENiagaraScriptUsage, FString> NiagaraDynamicInputScriptUsageNaming;

private:

protected:

public:

	UAssetNamingPluginSettings();

};

