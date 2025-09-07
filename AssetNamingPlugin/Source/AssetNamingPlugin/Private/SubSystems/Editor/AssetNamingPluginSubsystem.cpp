/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#include "AssetNamingPluginSubsystem.h"
#include "AssetNamingPluginSettings.h"
#include "ContentBrowserModule.h"
#include "IContentBrowserSingleton.h"
#include "AssetToolsModule.h"
#include "LogAssetNamingPlugin.h"
#include "AssetRegistry/AssetData.h"
#include "Engine/MapBuildDataRegistry.h"
#include "UObject/ObjectRedirector.h" 
#include "Engine/Blueprint.h"
#include "Animation/AnimBlueprint.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstance.h"
#include "Engine/Texture.h"
#include "NiagaraScript.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "Framework/MultiBox/MultiBoxDefs.h"


// Setup

void UAssetNamingPluginSubsystem::Initialize(FSubsystemCollectionBase& Collection) {
    Super::Initialize(Collection);

    // Add menu entry to request asset name validation.
    FContentBrowserModule& ContentBrowserModule = FModuleManager::LoadModuleChecked<FContentBrowserModule>("ContentBrowser");
    TArray<FContentBrowserMenuExtender_SelectedAssets>& MenuExtenders = ContentBrowserModule.GetAllAssetViewContextMenuExtenders();

    // Inject a menu entry on the asset menu every time one is opened by right clicking an asset.
    MenuExtenders.Add(FContentBrowserMenuExtender_SelectedAssets::CreateLambda([&](const TArray<FAssetData>& InAssetData) {
        TSharedRef<FExtender> MenuExtender = MakeShareable(new FExtender());

        TArray<UObject*> InSupportedObjects = GetSupportedAssetObjects(InAssetData);

        // If there are no supported objects, return as there is nothing to do in the menu.
        if (InSupportedObjects.Num() == 0) {
            return MenuExtender;
        }

        // If there is no "FerrefyPlugins" section in "CommonAssetActions" yet, create it. This is a single entry to group all the plugins in.
        MenuExtender->AddMenuExtension(
            "CommonAssetActions",
            EExtensionHook::After,
            TSharedPtr<FUICommandList>(),
            FMenuExtensionDelegate::CreateLambda([&](FMenuBuilder& MenuBuilder) {
                if (!MenuBuilder.GetMultiBox()->FindBlockFromNameAndType("FerrefyPluginsGroup", EMultiBlockType::Heading)) {
                    UE_LOG(LogAssetNamingPlugin, VeryVerbose, TEXT("FerrefyPlugins section will be created."));
                    MenuBuilder.BeginSection("FerrefyPluginsGroup", NSLOCTEXT("ContentBrowser", "ContentBrowserSubMenu_FerrefyPlugins_Title", "Ferrefy Plugins"));
                    MenuBuilder.AddSubMenu(
                        NSLOCTEXT("AssetNamingPlugin", "ContentBrowserSubMenu_FerrefyPlugins_Title", "Ferrefy Plugins"),
                        NSLOCTEXT("AssetNamingPlugin", "ContentBrowserSubMenu_FerrefyPlugins_Title", "Ferrefy Plugins"),
                        FNewMenuDelegate::CreateLambda([&](FMenuBuilder& MenuBuilderX) {
                            MenuBuilderX.BeginSection("FerrefyPlugins", NSLOCTEXT("AssetNamingPlugin", "ContentBrowserSubMenu_FerrefyPlugins_Title", "Ferrefy Plugins"));
                            // Plugins should be submenus within this submenu, by using extensionhook "FerrefyPlugins"
                            MenuBuilderX.EndSection();
                        })
                    );
                    MenuBuilder.EndSection();
                }
            })
        );

        MenuExtender->AddMenuExtension(
            "FerrefyPlugins",
            EExtensionHook::After,
            TSharedPtr<FUICommandList>(),
            FMenuExtensionDelegate::CreateLambda([this, MenuExtender, InSupportedObjects](FMenuBuilder& MenuBuilder) {
                MenuBuilder.BeginSection(NAME_None, NSLOCTEXT("AssetNamingPlugin", "ContentBrowser_PluginTitle", "Asset Naming"));
                MenuBuilder.AddSubMenu(
                    NSLOCTEXT("AssetNamingPlugin", "ContentBrowser_PluginTitle", "Asset Naming"),
                    NSLOCTEXT("AssetNamingPlugin", "ContentBrowser_PluginTitle", "Asset Naming"),
                    FNewMenuDelegate::CreateLambda([this, MenuExtender, InSupportedObjects](FMenuBuilder& MenuBuilder) {
                        MenuBuilder.AddMenuEntry(
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserEntry_ApplyAssetNamingStyle", "Apply naming style"),
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserToolTip_ApplyAssetNamingStyle", "Updates the asset name to the configured prefix / suffix format."),
                            FSlateIcon(),
                            FUIAction(FExecuteAction::CreateLambda([this, InSupportedObjects]() {
                                ApplyNamingStyles(InSupportedObjects);
                            }))
                        );

                       MenuBuilder.AddMenuEntry(
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserEntry_RemoveAssetNamingStyle", "Remove naming style"),
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserToolTip_RemoveAssetNamingStyle", "Removes the configured prefix / suffix format from an asset name."),
                            FSlateIcon(),
                            FUIAction(FExecuteAction::CreateLambda([this, InSupportedObjects]() {
                               RemoveNamingStyles(InSupportedObjects);
                            }))
                        );

                       MenuBuilder.AddMenuEntry(
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserEntry_RemoveAssetNamingStylePrefix", "Remove naming style prefix"),
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserToolTip_RemoveAssetNamingStylePrefix", "Removes the configured prefix format from an asset name."),
                            FSlateIcon(),
                            FUIAction(FExecuteAction::CreateLambda([this, InSupportedObjects]() {
                               RemoveStylePrefixes(InSupportedObjects);
                            }))
                        );

                       MenuBuilder.AddMenuEntry(
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserEntry_RemoveAssetNamingStyleSuffix", "Remove naming style suffix"),
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserToolTip_RemoveAssetNamingStyleSuffix", "Removes the configured suffix format from an asset name."),
                            FSlateIcon(),
                            FUIAction(FExecuteAction::CreateLambda([this, InSupportedObjects]() {
                               RemoveStyleSuffixes(InSupportedObjects);
                            }))
                        );

                       MenuBuilder.AddMenuEntry(
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserEntry_RemoveAssetUnderscorePrefix", "Remove any underscore prefix"),
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserToolTip_RemoveAssetUnderscorePrefix", "Removes any prefix ending with an underscore from an asset name."),
                            FSlateIcon(),
                            FUIAction(FExecuteAction::CreateLambda([this, InSupportedObjects]() {
                               RemoveUnderscorePrefixes(InSupportedObjects);
                            }))
                        );

                       MenuBuilder.AddMenuEntry(
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserEntry_RemoveAssetUnderscoreSuffix", "Remove any underscore suffix"),
                            NSLOCTEXT("AssetNamingPlugin", "ContentBrowserToolTip_RemoveAssetUnderscoreSuffix", "Removes any suffix starting with an underscore from an asset name."),
                            FSlateIcon(),
                            FUIAction(FExecuteAction::CreateLambda([this, InSupportedObjects]() {
                               RemoveUnderscoreSuffixes(InSupportedObjects);
                            }))
                        );
                    })
                );
                MenuBuilder.EndSection();
            })
        );

        return MenuExtender;
    }));
}

// Validation

TArray<UObject*> UAssetNamingPluginSubsystem::GetSupportedAssetObjects(const TArray<FAssetData>& InAssetData) const {
    TArray<UObject*> Objects = TArray<UObject*>();
    for (const FAssetData& AssetDataX : InAssetData) {
        Objects.Add(AssetDataX.GetAsset());
    }
    return GetSupportedObjects(Objects);
}

TArray<UObject*> UAssetNamingPluginSubsystem::GetSupportedObjects(const TArray<UObject*>& InObjects) const {
    TArray<UObject*> OutObjects = TArray<UObject*>();
    for (UObject* ObjectX : InObjects) {
        if (IsSupportedObject(ObjectX)) {
            OutObjects.Add(ObjectX);
        }
    }
    return OutObjects;
}

bool UAssetNamingPluginSubsystem::IsSupportedObject(const UObject* InObject) const {
    // Some assets may never be processed as it would lead to errors or corruption.
    // Those assets are hardcoded exclusions (Level build data, redirectors etc.).
    if (!IsValid(InObject)) {
        UE_LOG(LogAssetNamingPlugin, Warning, TEXT("InObject invalid."));
        return false;
    }
    if (!InObject->IsAsset()) {
        UE_LOG(LogAssetNamingPlugin, VeryVerbose, TEXT("InObject %s is not an asset, not supported to rename."), *InObject->GetName());
        return false;
    }
    if (!InObject->GetPackage()) {
        UE_LOG(LogAssetNamingPlugin, VeryVerbose, TEXT("InObject %s package is not invalid, not supported to rename."), *InObject->GetName());
        return false;
    }

    if (InObject->IsA(UMapBuildDataRegistry::StaticClass())
        || InObject->IsA(UObjectRedirector::StaticClass())) {
        UE_LOG(LogAssetNamingPlugin, VeryVerbose, TEXT("InObject is not supported to rename, because it is a %s."), *InObject->GetClass()->GetName());
        return false;
    }

    return true;
}

bool UAssetNamingPluginSubsystem::FindStylePrefixAndSuffixForObject(const UObject* InObject, FString& OutPrefix, FString& OutSuffix) const {
    OutPrefix = "";
    OutSuffix = "";
    if (!IsSupportedObject(InObject)) {
        return false;
    }

    const UAssetNamingPluginSettings* AssetNamingSettings = GetDefault<UAssetNamingPluginSettings>();

    // Find a file name format for the asset class.
    FString OutNameFormatString = "";

    // Test for a specific type first like an interface, function library or macro library.
    if (OutNameFormatString.IsEmpty()) {
        if (const UBlueprint* Blueprint = Cast<UBlueprint>(InObject)) {
            if (const UAnimBlueprint* AnimBlueprint = Cast<UAnimBlueprint>(InObject)) {
                const FString* BPTypeName = AssetNamingSettings->AnimationBlueprintTypeNaming.Find(AnimBlueprint->BlueprintType);
                if (BPTypeName) {
                    OutNameFormatString = *BPTypeName;
                }
            }
            else {
                const FString* BPTypeName = AssetNamingSettings->BlueprintTypeNaming.Find(Blueprint->BlueprintType);
                if (BPTypeName) {
                    OutNameFormatString = *BPTypeName;
                }
            }
        }
    }

    // Test for data types of assets not blueprint, with a special naming system.
    if (OutNameFormatString.IsEmpty()) {
        if (const UMaterial* Material = Cast<UMaterial>(InObject)) {
            const FString* StringPtr = AssetNamingSettings->MaterialDomainNaming.Find(Material->MaterialDomain);
            if (StringPtr) {
                OutNameFormatString = *StringPtr;
            }
        }
        else if (const UMaterialInstance* MaterialInst = Cast<UMaterialInstance>(InObject)) {
            if (MaterialInst->GetMaterial()) {
                const FString* StringPtr = AssetNamingSettings->MaterialInstanceDomainNaming.Find(MaterialInst->GetMaterial()->MaterialDomain);
                if (StringPtr) {
                    OutNameFormatString = *StringPtr;
                }        
            }
        }
        else if (const UTexture* Texture = Cast<UTexture>(InObject)) {
            const FString* StringPtr = AssetNamingSettings->TextureGroupNaming.Find(Texture->LODGroup);
            if (StringPtr) {
                OutNameFormatString = *StringPtr;
            }
        }
        else if (const UNiagaraScript* NiagaraScript = Cast<UNiagaraScript>(InObject)) {
            const FString* StringPtr = AssetNamingSettings->NiagaraDynamicInputScriptUsageNaming.Find(NiagaraScript->GetUsage());
            if (StringPtr) {
                OutNameFormatString = *StringPtr;
            }
        }
    }

    if (OutNameFormatString.IsEmpty()) {
        // Attempt to find the class of the asset itself, which should spit out things like UBlueprint, UWidgetBlueprint, but also less obvious assets like datatable, texture, material function, blackboard, niagara system, etc.
        // This gives us all the other datatypes we were still missing (if registered properly).
        // We still need to walk up the ancestor classes of the asset itself sometimes, for example if you register UStruct
        // , to get from your blueprint struct asset to UStruct the path looks like UUserDefinedStruct > UScriptStruct > UStruct.
        const UClass* ObjectClassToTest = InObject->GetClass();
        while (IsValid(ObjectClassToTest)) {
            const FString* BPName = BPName = AssetNamingSettings->AssetNaming.Find(ObjectClassToTest);
            if (BPName != nullptr) {
                UE_LOG(LogAssetNamingPlugin, VeryVerbose, TEXT("Found a match in the AssetNaming map  (InObject->GetClass() (inc. ancestors)): %s, matching class: %s."), **BPName, *ObjectClassToTest->GetName());
                OutNameFormatString = *BPName;
                break;
            }

            // Else move up the ancestors.
            ObjectClassToTest = ObjectClassToTest->GetSuperClass();
        }

        // We can attempt to retrieve the name from within UBlueprint and not every asset casts to UBlueprint, which is an easy way to miss your type's registration. 
        // This is not always possible but could give the most detailed result (Controller, BP_SomeAiController, SceneComponent, Pawn etc.). 
        // Because this gives the most detailed result it may override the asset class of the previous step.
        // Attempting to work with some classes in here might not compile (include issues).
        // Take care not to mix up classes like UEditorUtilityWidgetBlueprint and UEditorUtilityWidget when registering your asset / blueprint classes in the AssetNamingPluginSettings.
        const UBlueprint* Blueprint = Cast<UBlueprint>(InObject);
        // UBlueprint::ParentClass gives you either a blueprint or a c++ type.
        const UClass* BlueprintParentClass = IsValid(Blueprint) ? Blueprint->ParentClass : nullptr;
        if (IsValid(BlueprintParentClass)) {
            // From UBlueprint::ParentClass you can walk up the ancestor chain using UClass::GetSuperClass which will be either native or not.
            // You can check if it's native with UClass::IsNative().
            // There are some difficulties casting to a super class (for example attempting to work with UActorActionUtility in the AssetNamingPluginSettings will not compile)
            // , So any assets that you don't / can't find this way should be attempted another way.
            const UClass* ClassToFind = BlueprintParentClass;
            while (IsValid(ClassToFind)) {
                if (ClassToFind == UObject::StaticClass()) {
                    // I am going to exclude UObject since a found UObject would produce less detailed results (UObject instead of UWidgetBlueprint). TODO see if this is enough.
                    // Worst case this leads to a name configured for an ancestor class instead of an asset type (what I mean with less detail).
                    break;
                }
                const FString* BPName = BPName = AssetNamingSettings->AssetNaming.Find(ClassToFind);
                if (BPName != nullptr) {
                    UE_LOG(LogAssetNamingPlugin, VeryVerbose, TEXT("Found a match in the AssetNaming map  (UBlueprint->ParentClass or ->GetSuperClass()): %s, matching class: %s."), **BPName, *ClassToFind->GetName());
                    OutNameFormatString = *BPName;
                    break;
                }

                // Else move up the ancestors.
                ClassToFind = ClassToFind->GetSuperClass();
            }
        }
    }

    // Return if there is still no format.
    if (OutNameFormatString.IsEmpty()) {
        UE_LOG(LogAssetNamingPlugin, Warning, TEXT("Found no matching naming format for this asset."));
        return false;
    }

    // Build the final name.

    if (!OutNameFormatString.Split("*", &OutPrefix, &OutSuffix)) {
        UE_LOG(LogAssetNamingPlugin, Error, TEXT("OutNameFormatString (%s) has the wrong format. An asterisk is required to separate the prefix from the suffix of the final name"), *OutNameFormatString);
        return false;
    }

    return true;
}

void UAssetNamingPluginSubsystem::RenameObject(UObject* InObject, const FString& InNewName) const {
    if (!IsSupportedObject(InObject)) {
        return;
    }
    if (InNewName.Equals(InObject->GetName())) {
        // Return if the equal to the original name, as nothing would change.
        return;
    }

    // Review . doesn't work. there should be a faster solution to check for dupe names similar to:
    //if (!StaticFindObjectFastSafe(InObject->GetClass(), InObject->GetOuter(), *FinalName, false))

    // Allow multiple attempts, which is useful to avoid duplicate names.
    const FAssetToolsModule& AssetToolsModule = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools");
    const FString PackagePath = FPackageName::GetLongPackagePath(InObject->GetPackage()->GetName());
    FString FinalName = InNewName;
    const FString TempName = FinalName;
    for (int i = 0; i < 11; i++) {
        if (i > 0) {
            // on a next attempt add a count suffix, since we are likely dealing with a duplicate name.
            FinalName = FString(TempName + "_" + FString::FromInt(i));
        }
        TArray<FAssetRenameData> AssetsAndNames;
        AssetsAndNames.Add(FAssetRenameData(InObject, PackagePath, FinalName));
        if (AssetToolsModule.Get().RenameAssets(AssetsAndNames)) {
            UE_LOG(LogAssetNamingPlugin, Warning, TEXT("Asset renamed to match the AssetNamingSettings naming system: %s"), *InObject->GetName());
            return;
        }
    }

    // At this point something fatal happened.
    UE_LOG(LogAssetNamingPlugin, Error, TEXT("Asset could not be renamed, even after additional attempts with index suffixes. Check for duplicate names or errors from the AssetToolsModule."));
}


void UAssetNamingPluginSubsystem::ApplyNamingStyles(TArray<UObject*> InObjects) const {
    for (UObject* ObjectX : InObjects) {
        ApplyNamingStyle(ObjectX);
    }
}

void UAssetNamingPluginSubsystem::ApplyNamingStyle(UObject* InObject) const {
    if (!IsSupportedObject(InObject)) {
        return;
    }

    FString Prefix = "";
    FString Suffix = "";
    if (!FindStylePrefixAndSuffixForObject(InObject, Prefix, Suffix)) {
        return;
    }

    FString FinalName = InObject->GetName();

    // Add suffix if not present already.
    if (!FinalName.StartsWith(Prefix)) {
        FinalName = FString(Prefix + FinalName);
    }
    // Add suffix if not present already.
    if (!FinalName.EndsWith(Suffix)) {
        FinalName = FString(FinalName + Suffix);
    }

    // At this point we will attempt to update the name.

    RenameObject(InObject, FinalName);
}

void UAssetNamingPluginSubsystem::RemoveStylePrefixes(TArray<UObject*> InObjects) const {
    for (UObject* ObjectX : InObjects) {
        RemoveStylePrefix(ObjectX);
    }
}

void UAssetNamingPluginSubsystem::RemoveStylePrefix(UObject* InObject) const {
    if (!IsSupportedObject(InObject)) {
        UE_LOG(LogAssetNamingPlugin, Warning, TEXT("Aborting. Asset is not supported to safely RemoveStylePrefix()."));
        return;
    }

    FString Prefix = "";
    FString Suffix = "";
    if (!FindStylePrefixAndSuffixForObject(InObject, Prefix, Suffix)) {
        return;
    }

    FString NewName = InObject->GetName();
    if (NewName.RemoveFromStart(Prefix)) {
        RenameObject(InObject, NewName);
    }
}

void UAssetNamingPluginSubsystem::RemoveStyleSuffixes(TArray<UObject*> InObjects) const {
    for (UObject* ObjectX : InObjects) {
        RemoveStyleSuffix(ObjectX);
    }
}

void UAssetNamingPluginSubsystem::RemoveStyleSuffix(UObject* InObject) const {
    if (!IsSupportedObject(InObject)) {
        UE_LOG(LogAssetNamingPlugin, Warning, TEXT("Aborting. Asset is not supported to safely RemoveStyleSuffix()."));
        return;
    }

    FString Prefix = "";
    FString Suffix = "";
    if (!FindStylePrefixAndSuffixForObject(InObject, Prefix, Suffix)) {
        return;
    }


    FString NewName = InObject->GetName();
    if (NewName.RemoveFromEnd(Suffix)) {
        RenameObject(InObject, NewName);
    }
}

void UAssetNamingPluginSubsystem::RemoveNamingStyles(TArray<UObject*> InObjects) const {
    for (UObject* ObjectX : InObjects) {
        RemoveNamingStyle(ObjectX);
    }
}

void UAssetNamingPluginSubsystem::RemoveNamingStyle(UObject* InObject) const {
    if (!IsSupportedObject(InObject)) {
        UE_LOG(LogAssetNamingPlugin, Warning, TEXT("Aborting. Asset is not supported to safely RemoveAssetNamingStyle()."));
        return;
    }

    FString Prefix = "";
    FString Suffix = "";
    if (!FindStylePrefixAndSuffixForObject(InObject, Prefix, Suffix)) {
        return;
    }

    FString NewName = InObject->GetName();
    NewName.RemoveFromStart(Prefix);
    NewName.RemoveFromEnd(Suffix);
    RenameObject(InObject, NewName);
}

void UAssetNamingPluginSubsystem::RemoveUnderscorePrefixes(TArray<UObject*> InObjects) const {
    for (UObject* ObjectX : InObjects) {
        RemoveUnderscorePrefix(ObjectX);
    }
}

void UAssetNamingPluginSubsystem::RemoveUnderscorePrefix(UObject* InObject) const {
    if (!IsSupportedObject(InObject)) {
        UE_LOG(LogAssetNamingPlugin, Warning, TEXT("Aborting. Asset is not supported to safely RemoveAnyPrefix()."));
        return;
    }

    FString NewName = InObject->GetName();
    int32 OutIndex = INDEX_NONE;
    if (NewName.FindChar('_', OutIndex)) {
        NewName = NewName.RightChop(OutIndex + 1);
    }
    RenameObject(InObject, NewName);
}

void UAssetNamingPluginSubsystem::RemoveUnderscoreSuffixes(TArray<UObject*> InObjects) const {
    for (UObject* ObjectX : InObjects) {
        RemoveUnderscoreSuffix(ObjectX);
    }
}

void UAssetNamingPluginSubsystem::RemoveUnderscoreSuffix(UObject* InObject) const {
    if (!IsSupportedObject(InObject)) {
        UE_LOG(LogAssetNamingPlugin, Warning, TEXT("Aborting. Asset is not supported to safely RemoveAnySuffix()."));
        return;
    }

    FString NewName = InObject->GetName();
    int32 OutIndex = INDEX_NONE;
    if (NewName.FindLastChar('_', OutIndex)) {
        NewName = NewName.Left(OutIndex);
    }
    RenameObject(InObject, NewName);
}