/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/

using System.IO;
using UnrealBuildTool;

public class AssetNamingPlugin : ModuleRules {
	public AssetNamingPlugin(ReadOnlyTargetRules Target) : base(Target) {
		PrivatePCHHeaderFile = "Public/AssetNamingPlugin.h";
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		OptimizeCode = CodeOptimization.InShippingBuildsOnly;
		IWYUSupport = IWYUSupport.Full;

		// While testing if all headers are included properly, set the following:
		// PCHUsage = PCHUsageMode.NoSharedPCHs;
		// bUseUnity = false;

		IncludeSubDirectoriesRecursive(ModuleDirectory + "\\Private", true);
		IncludeSubDirectoriesRecursive(ModuleDirectory + "\\Public", false);
		
		PrivateDependencyModuleNames.AddRange(new string[] {
			"AssetRegistry"
			, "AIModule"
			, "AnimationBlueprintLibrary"
			, "AnimationModifiers"
			, "AnimationSharing"
			, "AssetTools"
			, "AudioSynesthesia"
			, "ChaosSolverEngine"
			, "ContentBrowser"
			, "Foliage"
			, "GeometryCollectionEngine"
			, "ImgMedia"
			, "Landscape"
			, "LevelSequence"
			, "MediaAssets"
			, "MotoSynth"
			, "Niagara"
			, "Niagara"
			, "NiagaraEditor"
			, "NiagaraShader"
			, "Paper2D"
			, "PhysicsCore"
			, "Slate"
			, "SlateCore"
			, "TemplateSequence"
			, "ToolMenus"
			, "UMG"
			, "UMGEditor"
			, "VariantManagerContent"
		});

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core" 
			, "CoreUObject"
			, "AnimationModifiers"
			, "Blutility"
			, "DeveloperSettings"
			, "EditorSubsystem"
			, "Engine"
			, "Niagara"
		});
	}

	private void IncludeSubDirectoriesRecursive(string DirectoryPathToSearch, bool bIsPrivate) {
		foreach (string DirectoryPath in Directory.GetDirectories(DirectoryPathToSearch)) {
			if (bIsPrivate) {
				PrivateIncludePaths.Add(DirectoryPath);
			}
			else {
				PublicIncludePaths.Add(DirectoryPath);
			}
			IncludeSubDirectoriesRecursive(DirectoryPath, bIsPrivate);
		}
	}
}
