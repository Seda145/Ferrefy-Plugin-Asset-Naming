/**Copyright 2025: Roy Wierer (Ferrefy). All Rights Reserved.**/
#include "AssetNamingPluginSettings.h"
#include "UObject/Class.h"
#include "UObject/Object.h"
#include "Engine/World.h"
#include "Camera/CameraShakeBase.h"
#include "Internationalization/StringTable.h"
#include "CameraAnimationSequence.h" 
#include "LevelSequence.h"
#include "TemplateSequence.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Character.h"
#include "Components/ActorComponent.h"
#include "Components/ChildActorComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EditorUtilityActorComponent.h"
#include "GameFramework/DamageType.h"
#include "GameFramework/SaveGame.h"
#include "WidgetBlueprint.h"
#include "Sound/SoundSourceBus.h"
#include "GameFramework/GameMode.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameState.h"
#include "GameFramework/GameStateBase.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerController.h"
#include "Camera/PlayerCameraManager.h"
#include "AIController.h"
#include "GameFramework/HUD.h" 
#include "Animation/AnimCompositeBase.h"
#include "Animation/AnimBlueprint.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AnimationModifier.h"
#include "Animation/AnimCompositeBase.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimMontage.h"
#include "AnimationSharingSetup.h"
#include "Animation/AnimBoneCompressionSettings.h"
#include "Animation/AnimCurveCompressionSettings.h"
#include "PaperFlipbook.h"
#include "Animation/PoseAsset.h"
#include "Animation/AimOffsetBlendSpace.h"
#include "Animation/AimOffsetBlendSpace1D.h"
#include "Animation/BlendSpace.h"
#include "Animation/BlendSpace1D.h"
#include "EditorUtilityBlueprint.h"
#include "EditorUtilityWidgetBlueprint.h"
#include "Engine/TriggerBase.h"
#include "Engine/TriggerBox.h"
#include "Engine/TriggerSphere.h"
#include "Engine/TriggerCapsule.h"
#include "Engine/DataTable.h"
#include "Curves/CurveFloat.h"
#include "Curves/CurveVector.h"
#include "Curves/CurveLinearColor.h"
#include "Styling/SlateWidgetStyleAsset.h"
#include "Slate/SlateBrushAsset.h"
#include "Engine/Font.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BTDecorator.h"
#include "BehaviorTree/BTService.h"
#include "BehaviorTree/BTTaskNode.h"
#include "EnvironmentQuery/EnvQuery.h"
#include "EnvironmentQuery/EnvQueryContext.h"
#include "Materials/MaterialParameterCollection.h" 
#include "Materials/Material.h"
#include "MaterialDomain.h"
#include "Materials/MaterialInstance.h"
#include "Materials/MaterialFunctionInstance.h"
#include "Materials/MaterialFunctionMaterialLayer.h"
#include "Materials/MaterialFunctionMaterialLayerBlend.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/Skeleton.h"
#include "PhysicsEngine/PhysicsAsset.h"
#include "Engine/Texture.h"
#include "Engine/VolumeTexture.h"
#include "Particles/ParticleSystem.h"
#include "LandscapeGrassType.h"
#include "FoliageType_InstancedStaticMesh.h"
#include "FoliageType_Actor.h"
#include "GameFramework/ForceFeedbackEffect.h"
#include "NiagaraScript.h"
#include "NiagaraEffectType.h"
#include "NiagaraEmitter.h"
#include "NiagaraSystem.h"
#include "NiagaraParameterCollection.h"
#include "NiagaraActor.h"
#include "Engine/TextureRenderTarget2DArray.h"
#include "Engine/CanvasRenderTarget2D.h"
#include "Engine/TextureRenderTargetCube.h"
#include "Engine/TextureRenderTarget2D.h"
#include "MediaTexture.h"
#include "VT/RuntimeVirtualTexture.h"
#include "Engine/SubsurfaceProfile.h"
#include "Engine/Texture2DArray.h"
#include "Engine/TextureRenderTargetVolume.h"
#include "FileMediaSource.h"
#include "ImgMediaSource.h"
#include "MediaPlayer.h"
#include "MediaPlaylist.h"
#include "PlatformMediaSource.h"
#include "StreamMediaSource.h"
#include "Engine/CompositeCurveTable.h"
#include "Engine/CompositeDataTable.h"
#include "Curves/CurveLinearColorAtlas.h"
#include "Engine/DataAsset.h"
#include "LevelVariantSets.h"
#include "Engine/ObjectLibrary.h"
#include "Engine/PreviewMeshCollection.h"
#include "GameFramework/TouchInterface.h"
#include "PaperSprite.h"
#include "PaperTileMap.h"
#include "PaperTileSet.h"
#include "Chaos/ChaosPhysicalMaterial.h"
#include "Chaos/ChaosSolver.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "GeometryCollection/GeometryCollectionCache.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "PhysicalMaterials/PhysicalMaterialMask.h"
#include "Sound/SoundClass.h"
#include "Sound/SoundWave.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundConcurrency.h"
#include "AudioSynesthesiaNRT.h"
#include "Sound/SoundMix.h"
#include "Sound/DialogueVoice.h"
#include "Sound/DialogueWave.h"
#include "Sound/ReverbEffect.h"
#include "Sound/SoundEffectSource.h"
#include "Sound/AudioBus.h"
#include "Sound/SoundSubmix.h"


UAssetNamingPluginSettings::UAssetNamingPluginSettings() {
	/**
	* Material Domain Naming
	*/ 
	MaterialDomainNaming.Add(EMaterialDomain::MD_DeferredDecal, "M_DD_*"); 
	MaterialDomainNaming.Add(EMaterialDomain::MD_LightFunction, "M_LF_*"); 
	MaterialDomainNaming.Add(EMaterialDomain::MD_PostProcess, "M_PP_*"); 
	MaterialDomainNaming.Add(EMaterialDomain::MD_Surface, "M_*"); 
	MaterialDomainNaming.Add(EMaterialDomain::MD_UI, "M_UI_*"); 
	MaterialDomainNaming.Add(EMaterialDomain::MD_Volume, "M_Vol_*"); 

	/**
	* Material Instance Domain Naming
	*/ 
	MaterialInstanceDomainNaming.Add(EMaterialDomain::MD_DeferredDecal, "M_DD_*_Inst"); 
	MaterialInstanceDomainNaming.Add(EMaterialDomain::MD_LightFunction, "M_LF_*_Inst"); 
	MaterialInstanceDomainNaming.Add(EMaterialDomain::MD_PostProcess, "M_PP_*_Inst"); 
	MaterialInstanceDomainNaming.Add(EMaterialDomain::MD_Surface, "M_*_Inst"); 
	MaterialInstanceDomainNaming.Add(EMaterialDomain::MD_UI, "M_UI_*_Inst"); 
	MaterialInstanceDomainNaming.Add(EMaterialDomain::MD_Volume, "M_Vol_*_Inst"); 

	/**
	* Texture Group Naming
	*/ 
	TextureGroupNaming.Add(TextureGroup::TEXTUREGROUP_WorldNormalMap, "T_*_N"); 
	TextureGroupNaming.Add(TextureGroup::TEXTUREGROUP_CharacterNormalMap, "T_*_N"); 
	TextureGroupNaming.Add(TextureGroup::TEXTUREGROUP_WeaponNormalMap, "T_*_N"); 
	TextureGroupNaming.Add(TextureGroup::TEXTUREGROUP_WeaponNormalMap, "T_*_N"); 
	TextureGroupNaming.Add(TextureGroup::TEXTUREGROUP_VehicleNormalMap, "T_*_N"); 
	TextureGroupNaming.Add(TextureGroup::TEXTUREGROUP_WorldSpecular, "T_*_S"); 
	TextureGroupNaming.Add(TextureGroup::TEXTUREGROUP_CharacterSpecular, "T_*_S"); 
	TextureGroupNaming.Add(TextureGroup::TEXTUREGROUP_VehicleSpecular, "T_*_S"); 
	// "T_*_D"		(Albedo)
	// "T_*_M"		(Metallic)
	// "T_*_S"		(Specular)
	// "T_*_R"		(Roughness)
	// "T_*_A"		(Anisotropy)
	// "T_*_EC"		(EmissiveColor)
	// "T_*_O"		(Opacity)
	// "T_*_OM"		(OpacityMask)
	// "T_*_N"		(Normal)
	// "T_*_T"		(Tangent)
	// "T_*_WPO"	(WorldPositionOffset)
	// "T_*_WD"		(WorldDisplacement)
	// "T_*_TM"		(TesselationMultiplier)
	// "T_*_SC"		(SubsurfaceColor)
	// "T_*_AO"		(AmbientOcclusion)
	// "T_*_PDO"	(PixelDepthOffset)

	/**
	* Blueprint Type Naming
	*/ 
	BlueprintTypeNaming.Add(EBlueprintType::BPTYPE_FunctionLibrary, "BPFL_*"); 
	BlueprintTypeNaming.Add(EBlueprintType::BPTYPE_MacroLibrary, "BPML_*"); 
	BlueprintTypeNaming.Add(EBlueprintType::BPTYPE_Interface, "BPI_*"); 

	/**
	* Animation Blueprint Type Naming
	*/ 
	AnimationBlueprintTypeNaming.Add(EBlueprintType::BPTYPE_Interface, "ALI_*"); 

	/**
	* Niagara Script Usage Naming
	*/ 
	NiagaraDynamicInputScriptUsageNaming.Add(ENiagaraScriptUsage::Function, "NiaScrUF_*"); 
	NiagaraDynamicInputScriptUsageNaming.Add(ENiagaraScriptUsage::Module, "NiaScrUM_*"); 
	NiagaraDynamicInputScriptUsageNaming.Add(ENiagaraScriptUsage::DynamicInput, "NiaScrUDI_*"); 

	/**
	* Asset Naming
	*/ 
	// Level
	AssetNaming.Add(UWorld::StaticClass(), "Level_*"); 
	// Localization
	AssetNaming.Add(UStringTable::StaticClass(), "ST_*"); 
	// Sequence
	AssetNaming.Add(ULevelSequence::StaticClass(), "LS_*"); 
	AssetNaming.Add(UCameraAnimationSequence::StaticClass(), "CamAS_*"); 
	AssetNaming.Add(UTemplateSequence::StaticClass(), "TS_*"); 
	// Blueprint
	AssetNaming.Add(AActor::StaticClass(), "BP_A_*"); 
	AssetNaming.Add(APawn::StaticClass(), "BP_Pawn_*"); 
	AssetNaming.Add(ACharacter::StaticClass(), "BP_Char_*"); 
	AssetNaming.Add(UActorComponent::StaticClass(), "BP_AC_*");
	AssetNaming.Add(UEditorUtilityActorComponent::StaticClass(), "BP_EUAC_*"); 
	AssetNaming.Add(UChildActorComponent::StaticClass(), "BP_CA_*"); 
	AssetNaming.Add(UWidgetComponent::StaticClass(), "BP_WC_*"); 
	AssetNaming.Add(USceneComponent::StaticClass(), "BP_SC_*"); 
	AssetNaming.Add(UStaticMeshComponent::StaticClass(), "BP_SMC_*"); 
	AssetNaming.Add(USkeletalMeshComponent::StaticClass(), "BP_SKMC_*"); 
	AssetNaming.Add(UDamageType::StaticClass(), "BP_DmgT_*"); 
	AssetNaming.Add(USaveGame::StaticClass(), "BP_SG_*"); 
	AssetNaming.Add(UWidgetBlueprint::StaticClass(), "WBP_*"); 
	AssetNaming.Add(UCameraShakeBase::StaticClass(), "BP_CamS_*"); 
	// Blueprint GameMode
	AssetNaming.Add(AGameMode::StaticClass(), "BP_GM_*"); 
	AssetNaming.Add(AGameModeBase::StaticClass(), "BP_GMB_*"); 
	AssetNaming.Add(AGameState::StaticClass(), "BP_GS_*"); 
	AssetNaming.Add(AGameStateBase::StaticClass(), "BP_GSB_*"); 
	AssetNaming.Add(UGameInstance::StaticClass(), "BP_GI_*"); 
	AssetNaming.Add(APlayerController::StaticClass(), "BP_PC_*"); 
	AssetNaming.Add(APlayerCameraManager::StaticClass(), "BP_PCM_*"); 
	AssetNaming.Add(AAIController::StaticClass(), "BP_AIC_*"); 
	AssetNaming.Add(AHUD::StaticClass(), "BP_HUD_*"); 
	// Blueprint Volumes
	AssetNaming.Add(ATriggerBase::StaticClass(), "BP_TrBase_*"); 
	AssetNaming.Add(ATriggerBox::StaticClass(), "BP_TrBox_*"); 
	AssetNaming.Add(ATriggerSphere::StaticClass(), "BP_TrSphere_*"); 
	AssetNaming.Add(ATriggerCapsule::StaticClass(), "BP_TrCaps_*"); 
	AssetNaming.Add(UAnimBlueprint::StaticClass(), "ABP_*"); 
	AssetNaming.Add(UAnimNotify::StaticClass(), "BP_AN_*"); 
	AssetNaming.Add(UAnimNotifyState::StaticClass(), "BP_ANS_*"); 
	AssetNaming.Add(UAnimationModifier::StaticClass(), "BP_AM_*"); 
	// Blueprint Editor Utility
	AssetNaming.Add(UEditorUtilityBlueprint::StaticClass(), "EUBP_*"); 
	AssetNaming.Add(UEditorUtilityWidgetBlueprint::StaticClass(), "EUWBP_*"); 
	// Animation
	AssetNaming.Add(UAnimSequence::StaticClass(), "AS_*"); 
	AssetNaming.Add(UAnimCompositeBase::StaticClass(), "ACB_*"); 
	AssetNaming.Add(UAnimMontage::StaticClass(), "AM_*"); 
	AssetNaming.Add(UAnimationSharingSetup::StaticClass(), "ASS_*"); 
	AssetNaming.Add(UAnimBoneCompressionSettings::StaticClass(), "ABCS_*"); 
	AssetNaming.Add(UAnimCurveCompressionSettings::StaticClass(), "ACCS_*"); 
	AssetNaming.Add(UPoseAsset::StaticClass(), "PA_*"); 
	AssetNaming.Add(UAimOffsetBlendSpace::StaticClass(), "AO_*"); 
	AssetNaming.Add(UAimOffsetBlendSpace1D::StaticClass(), "AO1_*"); 
	AssetNaming.Add(UBlendSpace::StaticClass(), "BS_*"); 
	AssetNaming.Add(UBlendSpace1D::StaticClass(), "BS1_*"); 
	// Data
	AssetNaming.Add(UEnum::StaticClass(), "E_*"); 
	AssetNaming.Add(UStruct::StaticClass(), "S_*"); 
	AssetNaming.Add(UDataTable::StaticClass(), "DT_*"); 
	AssetNaming.Add(UCurveFloat::StaticClass(), "Curve_*_F"); 
	AssetNaming.Add(UCurveVector::StaticClass(), "Curve_*_V"); 
	AssetNaming.Add(UCurveLinearColor::StaticClass(), "Curve_*_LC"); 
	// Slate
	AssetNaming.Add(USlateWidgetStyleAsset::StaticClass(), "SWS_*"); 
	AssetNaming.Add(USlateBrushAsset::StaticClass(), "SB_*"); 
	// Font
	AssetNaming.Add(UFont::StaticClass(), "Font_*"); 
	// AI
	AssetNaming.Add(UBlackboardData::StaticClass(), "BB_*"); 
	AssetNaming.Add(UBehaviorTree::StaticClass(), "BT_*"); 
	AssetNaming.Add(UBTDecorator::StaticClass(), "BTD_*"); 
	AssetNaming.Add(UBTService::StaticClass(), "BTS_*"); 
	AssetNaming.Add(UBTTaskNode::StaticClass(), "BTT_*"); 
	AssetNaming.Add(UEnvQuery::StaticClass(), "EQ_*"); 
	AssetNaming.Add(UEnvQueryContext::StaticClass(), "EQC_*"); 
	// Material
	AssetNaming.Add(UMaterialParameterCollection::StaticClass(), "MPC_*"); 
	AssetNaming.Add(UMaterialFunction::StaticClass(), "MF_*"); 
	AssetNaming.Add(UMaterialFunctionMaterialLayer::StaticClass(), "MFL_*"); 
	AssetNaming.Add(UMaterialFunctionMaterialLayerBlend::StaticClass(), "MFLB_*"); 
	AssetNaming.Add(UMaterialInstance::StaticClass(), "M_*_Inst"); 
	AssetNaming.Add(UMaterialFunctionInstance::StaticClass(), "MF_*_Inst"); 
	// Material (Surface)
	AssetNaming.Add(UMaterial::StaticClass(), "M_*"); 
	// Mesh
	AssetNaming.Add(UStaticMesh::StaticClass(), "SM_*"); 
	AssetNaming.Add(USkeletalMesh::StaticClass(), "SKM_*"); 
	AssetNaming.Add(USkeleton::StaticClass(), "SK_*"); 
	// Texture
	AssetNaming.Add(UTextureRenderTarget2D::StaticClass(), "TRT_*"); 
	AssetNaming.Add(UTextureRenderTarget2DArray::StaticClass(), "TRTA_*"); 
	AssetNaming.Add(UCanvasRenderTarget2D::StaticClass(), "CRT_*"); 
	AssetNaming.Add(UTextureRenderTargetCube::StaticClass(), "TRTC_*"); 
	AssetNaming.Add(UMediaTexture::StaticClass(), "MT_*"); 
	AssetNaming.Add(UTexture::StaticClass(), "T_*_D"); 
	AssetNaming.Add(UTexture2DArray::StaticClass(), "TA_*"); 
	AssetNaming.Add(URuntimeVirtualTexture::StaticClass(), "RVT_*"); 
	AssetNaming.Add(USubsurfaceProfile::StaticClass(), "USP_*"); 
	AssetNaming.Add(UTextureRenderTargetVolume::StaticClass(), "TRTV_*"); 
	AssetNaming.Add(UVolumeTexture::StaticClass(), "VT_*"); 
	// Media
	AssetNaming.Add(UFileMediaSource::StaticClass(), "FMS_*"); 
	AssetNaming.Add(UImgMediaSource::StaticClass(), "IMS_*"); 
	AssetNaming.Add(UMediaPlayer::StaticClass(), "MP_*"); 
	AssetNaming.Add(UMediaPlaylist::StaticClass(), "MPL_*"); 
	AssetNaming.Add(UPlatformMediaSource::StaticClass(), "PMS_*"); 
	AssetNaming.Add(UStreamMediaSource::StaticClass(), "SMS_*"); 
	// Particle System
	AssetNaming.Add(UParticleSystem::StaticClass(), "PS_*"); 
	// Landscape
	AssetNaming.Add(ULandscapeGrassType::StaticClass(), "LGT_*"); 
	// Foliage
	AssetNaming.Add(UFoliageType_InstancedStaticMesh::StaticClass(), "SMF_*"); 
	AssetNaming.Add(UFoliageType_Actor::StaticClass(), "AF_*"); 
	// Niagara
	AssetNaming.Add(UNiagaraScript::StaticClass(), "NiaScr_*"); 
	AssetNaming.Add(UNiagaraEffectType::StaticClass(), "NiaET_*"); 
	AssetNaming.Add(UNiagaraEmitter::StaticClass(), "NiaE_*"); 
	AssetNaming.Add(UNiagaraParameterCollection::StaticClass(), "NiaPC_*"); 
	AssetNaming.Add(UNiagaraParameterCollectionInstance::StaticClass(), "NiaPC_*_Inst"); 
	AssetNaming.Add(UNiagaraSystem::StaticClass(), "NiaS_*"); 
	AssetNaming.Add(ANiagaraActor::StaticClass(), "BP_NiaA_*"); 
	// Misc
	AssetNaming.Add(UForceFeedbackEffect::StaticClass(), "FFE_*"); 
	AssetNaming.Add(UCompositeCurveTable::StaticClass(), "CCT_*"); 
	AssetNaming.Add(UCompositeDataTable::StaticClass(), "CDT_*"); 
	AssetNaming.Add(UCurveLinearColorAtlas::StaticClass(), "CLCA_*"); 
	AssetNaming.Add(UDataAsset::StaticClass(), "DA_*"); 
	AssetNaming.Add(ULevelVariantSets::StaticClass(), "LVS_*"); 
	AssetNaming.Add(UObjectLibrary::StaticClass(), "OL_*"); 
	AssetNaming.Add(UPreviewMeshCollection::StaticClass(), "PMC_*"); 
	AssetNaming.Add(UTouchInterface::StaticClass(), "TI_*"); 
	// Paper2D
	AssetNaming.Add(UPaperFlipbook::StaticClass(), "PaperF_*"); 
	AssetNaming.Add(UPaperSprite::StaticClass(), "PaperS_*"); 
	AssetNaming.Add(UPaperTileMap::StaticClass(), "PaperTM_*"); 
	AssetNaming.Add(UPaperTileSet::StaticClass(), "PaperTS_*"); 
	// Physics
	AssetNaming.Add(UChaosPhysicalMaterial::StaticClass(), "ChaosPM_*"); 
	AssetNaming.Add(UChaosSolver::StaticClass(), "ChaosS_*"); 
	AssetNaming.Add(UGeometryCollection::StaticClass(), "GeoC_*"); 
	AssetNaming.Add(UGeometryCollectionCache::StaticClass(), "GeoCC_*"); 
	AssetNaming.Add(UPhysicsAsset::StaticClass(), "PhysA_*"); 
	AssetNaming.Add(UPhysicalMaterial::StaticClass(), "PhysM_*"); 
	AssetNaming.Add(UPhysicalMaterialMask::StaticClass(), "PhysMM_*"); 
	// Sound
	AssetNaming.Add(USoundWave::StaticClass(), "SW_*"); 
	AssetNaming.Add(USoundCue::StaticClass(), "SC_*"); 
	AssetNaming.Add(USoundClass::StaticClass(), "SClass_*"); 
	AssetNaming.Add(USoundMix::StaticClass(), "SMix_*"); // (SoundClassMix) 
	AssetNaming.Add(USoundAttenuation::StaticClass(), "SA_*"); 
	AssetNaming.Add(USoundConcurrency::StaticClass(), "SCo_*"); 
	AssetNaming.Add(UAudioSynesthesiaNRT::StaticClass(), "ASNRT_*"); 
	AssetNaming.Add(UAudioSynesthesiaNRTSettings::StaticClass(), "ASNRTS_*"); 
	AssetNaming.Add(UDialogueVoice::StaticClass(), "DV_*"); 
	AssetNaming.Add(UDialogueWave::StaticClass(), "DW_*"); 
	AssetNaming.Add(UReverbEffect::StaticClass(), "RE_*"); 
	AssetNaming.Add(USoundEffectSourcePreset::StaticClass(), "SESP_*"); 
	AssetNaming.Add(USoundEffectSourcePresetChain::StaticClass(), "SESPC_*"); 
	AssetNaming.Add(USoundEffectSubmixPreset::StaticClass(), "SESubP_*"); 
	AssetNaming.Add(UAudioBus::StaticClass(), "AB_*"); 
	AssetNaming.Add(UEndpointSubmix::StaticClass(), "ESub_*"); 
	AssetNaming.Add(USoundSubmix::StaticClass(), "SSub_*"); 
	AssetNaming.Add(USoundfieldEndpointSubmix::StaticClass(), "SFESub_*"); 
	AssetNaming.Add(USoundfieldSubmix::StaticClass(), "SFSub_*"); 
	AssetNaming.Add(USoundSourceBus::StaticClass(), "SSB_*"); 
	// *_fl		(Surround Front Left)
	// *_fr		(Surround Front Right)
	// *_fc		(Surround Front Center)
	// *_lf		(Surround Low Frequency)
	// *_sl		(Surround Side Left)
	// *_sr		(Surround Side Right)
	// *_bl		(Surround Back Left)
	// *_br		(Surround Back Right)

}