// sbase_package_classes.cpp -- the SBase package, the game itself, constructs its UClass objects
#include "../object/registered_classes.h"

DECLARE_BASE_CLASS(AActor, UObject);
DECLARE_BASE_CLASS(AEffects, AActor);
DECLARE_BASE_CLASS(AEmitter, AActor);
DECLARE_BASE_CLASS(AInfo, AActor);
DECLARE_BASE_CLASS(AGameInfo, AInfo);
DECLARE_BASE_CLASS(AHUD, AActor);
DECLARE_BASE_CLASS(AInventory, AActor);
DECLARE_BASE_CLASS(ALight, AActor);
DECLARE_BASE_CLASS(ALocalMessage, AInfo);
DECLARE_BASE_CLASS(AMotionTrackingVision, AActor);
DECLARE_BASE_CLASS(AMover, AActor);
DECLARE_BASE_CLASS(APawn, AActor);
DECLARE_BASE_CLASS(AController, AActor);
DECLARE_BASE_CLASS(APlayerController, AController);
DECLARE_BASE_CLASS(AProjectile, AActor);
DECLARE_BASE_CLASS(AProjector, AActor);
DECLARE_BASE_CLASS(ASImpactEffectBase, AActor);
DECLARE_BASE_CLASS(AReplicationInfo, AInfo);
DECLARE_BASE_CLASS(ATeamInfo, AReplicationInfo);
DECLARE_BASE_CLASS(ATriggers, AActor);
DECLARE_BASE_CLASS(AInternetInfo, AInfo);
DECLARE_BASE_CLASS(AInternetLink, AInternetInfo);
DECLARE_BASE_CLASS(AUdpLink, AInternetLink);
DECLARE_BASE_CLASS(ABrush, AActor);
DECLARE_BASE_CLASS(AVolume, ABrush);
DECLARE_BASE_CLASS(UMatchInfo, UObject);
DECLARE_BASE_CLASS(UPersistentData, UObject);

DECLARE_REGISTERED_CLASS(ASBasicGamePlayObject, AActor);
DECLARE_REGISTERED_CLASS(ASGamePlayObject, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASVitre, ASGamePlayObject);
DECLARE_REGISTERED_CLASS(ASInteractObject, AActor);
DECLARE_REGISTERED_CLASS(ASMineProxInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(ASStickyCamInteraction, ASMineProxInteraction);
DECLARE_REGISTERED_CLASS(ASCoronaLight, ALight);
DECLARE_REGISTERED_CLASS(ASGadget, AInventory);
DECLARE_REGISTERED_CLASS(ASGadHeartBeatSensor, ASGadget);
DECLARE_REGISTERED_CLASS(ASPoisonEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASGadMultiMinesLauncher, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadMultiPresDetectorLauncher, ASGadMultiMinesLauncher);
DECLARE_REGISTERED_CLASS(ASWeaponDefenseDummy, AActor);
DECLARE_REGISTERED_CLASS(ASWeaponDefenseDummy_Uzi, ASWeaponDefenseDummy);
DECLARE_REGISTERED_CLASS(ASWeaponDefenseDummy_Shotgun, ASWeaponDefenseDummy);
DECLARE_REGISTERED_CLASS(ASWeapon, AInventory);
DECLARE_REGISTERED_CLASS(ASWeaponDefense, ASWeapon);
DECLARE_REGISTERED_CLASS(ASWeaponDefense_Uzi, ASWeaponDefense);
DECLARE_REGISTERED_CLASS(ASMateInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(ASRemoveSpyBulletInteraction, ASMateInteraction);
DECLARE_REGISTERED_CLASS(ASBackPackInteraction, ASMateInteraction);
DECLARE_REGISTERED_CLASS(ASHealMateInteraction, ASMateInteraction);
DECLARE_REGISTERED_CLASS(ASGadBackPack, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadGasMask, ASGadget);
DECLARE_REGISTERED_CLASS(ASMines, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASMinePiegeSpy, ASMines);
DECLARE_REGISTERED_CLASS(ASMinePoison, ASMinePiegeSpy);
DECLARE_REGISTERED_CLASS(ASImpactEffectShocker, ASImpactEffectBase);
DECLARE_REGISTERED_CLASS(ASImpactEffectShockerMetal, ASImpactEffectBase);
DECLARE_REGISTERED_CLASS(ASWeaponDefense_Shotgun, ASWeaponDefense);
DECLARE_REGISTERED_CLASS(ASOrientableObject, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASStickyCam, ASOrientableObject);
DECLARE_REGISTERED_CLASS(ASCamNetwork, ASStickyCam);
DECLARE_REGISTERED_CLASS(ASGadCamNetwork, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadGrenLauncher, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadFlashBang, ASGadGrenLauncher);
DECLARE_REGISTERED_CLASS(ASGadChaffeGrenade, ASGadGrenLauncher);
DECLARE_REGISTERED_CLASS(ASGadFlareLauncher, ASGadGrenLauncher);
DECLARE_REGISTERED_CLASS(ASGadFragGrenade, ASGadGrenLauncher);
DECLARE_REGISTERED_CLASS(ASGadPhosphoLauncher, ASGadGrenLauncher);
DECLARE_REGISTERED_CLASS(ASGadSmokeGrenade, ASGadGrenLauncher);
DECLARE_REGISTERED_CLASS(ASShareObjectInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(ASExtincteur, AActor);
DECLARE_REGISTERED_CLASS(ASAmmoStockInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(ASTazerEmitter, AEffects);
DECLARE_REGISTERED_CLASS(ASDouilleEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASFlashLight, ALight);
DECLARE_REGISTERED_CLASS(ASFlashLight_FragGrenade, ASFlashLight);
DECLARE_REGISTERED_CLASS(ASExtincteurEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASFlareCourseEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASFlareEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASGoggle, AActor);
DECLARE_REGISTERED_CLASS(ASAlarm, AActor);
DECLARE_REGISTERED_CLASS(ASAmbientSoundTrigger, ATriggers);
DECLARE_REGISTERED_CLASS(ASAmmoStock, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASBasePawn, APawn);
DECLARE_REGISTERED_CLASS(ASBloodSplat, AProjector);
DECLARE_REGISTERED_CLASS(ASObjectiveTrigger, ASGamePlayObject);
DECLARE_REGISTERED_CLASS(ASBombTargetObjectiveTrigger, ASObjectiveTrigger);
DECLARE_REGISTERED_CLASS(ASCamera, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASChaffeEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASComputerInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(ASComputerObjectiveTrigger, ASObjectiveTrigger);
DECLARE_REGISTERED_CLASS(ASFireTrace, AEffects);
DECLARE_REGISTERED_CLASS(ASFlag, ASObjectiveTrigger);
DECLARE_REGISTERED_CLASS(ASFlagDropZone, ASObjectiveTrigger);
DECLARE_REGISTERED_CLASS(ASFlashBang, AEmitter);
DECLARE_REGISTERED_CLASS(ASFragLaunchEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASGadBomb, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadNoiseEmitter, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadStickyCam, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadTazerLauncher, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadTorche, ASGadget);
DECLARE_REGISTERED_CLASS(ASGadTorcheLaser, ASGadget);
DECLARE_REGISTERED_CLASS(ASGameInfo, AGameInfo);
DECLARE_REGISTERED_CLASS(ASGameMessages, ALocalMessage);
DECLARE_REGISTERED_CLASS(ASGoggleBeam, AActor);
DECLARE_REGISTERED_CLASS(ASGPOControl, AActor);
DECLARE_REGISTERED_CLASS(ASGrenadeExplosion, AEmitter);
DECLARE_REGISTERED_CLASS(ASHud, AHUD);
DECLARE_REGISTERED_CLASS(ASInteractionManager, AActor);
DECLARE_REGISTERED_CLASS(ASInterrupteur, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASLANClientLink, AUdpLink);
DECLARE_REGISTERED_CLASS(ASLANServerLink, AUdpLink);
DECLARE_REGISTERED_CLASS(ASLaserBeam, AEffects);
DECLARE_REGISTERED_CLASS(ASLaserBeam_MineLaser, ASLaserBeam);
DECLARE_REGISTERED_CLASS(ASLaserProjector, AProjector);
DECLARE_REGISTERED_CLASS(ASLaserTrigger, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASLeaveInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(USMatchInfo, UMatchInfo);
DECLARE_REGISTERED_CLASS(ASMineLaser, ASMines);
DECLARE_REGISTERED_CLASS(ASMineProx, ASMines);
DECLARE_REGISTERED_CLASS(ASObjective, AActor);
DECLARE_REGISTERED_CLASS(ASMission, ASObjective);
DECLARE_REGISTERED_CLASS(ASMotionTrackingVision, AMotionTrackingVision);
DECLARE_REGISTERED_CLASS(ASMuzzleFlash, AActor);
DECLARE_REGISTERED_CLASS(ASMuzzleSticky, ASMuzzleFlash);
DECLARE_REGISTERED_CLASS(ASNoiseEmitter, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASPawnAttaque, ASBasePawn);
DECLARE_REGISTERED_CLASS(ASPAWNDEFENSE, ASBasePawn);
DECLARE_REGISTERED_CLASS(ASPhosphoEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASPickupInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(ASPlayerCam, AActor);
DECLARE_REGISTERED_CLASS(ASPlayerController, APlayerController);
DECLARE_REGISTERED_CLASS(ASProjGrenade, AProjectile);
DECLARE_REGISTERED_CLASS(ASProjChaffe, ASProjGrenade);
DECLARE_REGISTERED_CLASS(ASProjFlare, ASProjGrenade);
DECLARE_REGISTERED_CLASS(ASProjFlashBang, ASProjGrenade);
DECLARE_REGISTERED_CLASS(ASProjFrag, ASProjGrenade);
DECLARE_REGISTERED_CLASS(ASProjMarqueurSpy, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASProjPhospho, ASProjGrenade);
DECLARE_REGISTERED_CLASS(ASProjSmoke, ASProjGrenade);
DECLARE_REGISTERED_CLASS(ASRJ45Checker, AActor);
DECLARE_REGISTERED_CLASS(ASSavedMove, AInfo);
DECLARE_REGISTERED_CLASS(ASSmokeEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASSmokeLaunchEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASSpyBulletLauncher, ASGadget);
DECLARE_REGISTERED_CLASS(ASStickyCamEmitter, AEmitter);
DECLARE_REGISTERED_CLASS(ASTriggerInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(ASTriggerLight, ALight);
DECLARE_REGISTERED_CLASS(ASVolumetricSensor, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASWeaponAttaque, ASWeapon);
DECLARE_REGISTERED_CLASS(USPlayerProfile, UObject);
DECLARE_REGISTERED_CLASS(USXBoxLiveRef, UObject);
DECLARE_REGISTERED_CLASS(ASTeamInfo, ATeamInfo);
DECLARE_REGISTERED_CLASS(ASFlashGen, ALight);
DECLARE_REGISTERED_CLASS(ASZoneTips, AActor);
DECLARE_REGISTERED_CLASS(ASInfirmary, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASLift, AMover);
DECLARE_REGISTERED_CLASS(ASLiftDoor, AMover);
DECLARE_REGISTERED_CLASS(ASMagicEvent, AActor);
DECLARE_REGISTERED_CLASS(USPersistentData, UPersistentData);
DECLARE_REGISTERED_CLASS(ASProjoFixe, ASOrientableObject);
DECLARE_REGISTERED_CLASS(ASAnimatedMesh, AActor);
DECLARE_REGISTERED_CLASS(USMapSettings, UObject);
DECLARE_REGISTERED_CLASS(ASBombTargetInteraction, ASInteractObject);
DECLARE_REGISTERED_CLASS(ASSprinkler, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASFlaque, ASBasicGamePlayObject);
DECLARE_REGISTERED_CLASS(ASDisk, ASObjectiveTrigger);
DECLARE_REGISTERED_CLASS(ASDamageVolume, AVolume);
DECLARE_REGISTERED_CLASS(ASNotifyNoise, AActor);
DECLARE_REGISTERED_CLASS(ASPresDetector, ASMines);
DECLARE_REGISTERED_CLASS(ASFlagDropZoneInteraction, ASInteractObject);

// RegisterSBaseClasses
void RegisterSBaseClasses()
{
    REGISTER_CLASS(ASVitre, 0x3c4, 0x0, ASGamePlayObject, UObject, NAME_SVitre, NAME_SBase);
    REGISTER_CLASS(ASStickyCamInteraction, 0x364, 0x0, ASMineProxInteraction, UObject,
                   NAME_SStickyCamInteraction, NAME_SBase);
    REGISTER_CLASS(ASCoronaLight, 0x30c, 0x0, ALight, UObject, NAME_SCoronaLight, NAME_SBase);
    REGISTER_CLASS(ASGadHeartBeatSensor, 0x370, 0x4, ASGadget, UObject,
                   NAME_SGadHeartBeatSensor, NAME_SBase);
    REGISTER_CLASS(ASPoisonEmitter, 0x364, 0x0, AEmitter, UObject, NAME_SPoisonEmitter, NAME_SBase);
    REGISTER_CLASS(ASGadMultiPresDetectorLauncher, 0x428, 0x4, ASGadMultiMinesLauncher, UObject,
                   NAME_SGadMultiPresDetectorLauncher, NAME_SBase);
    REGISTER_CLASS(ASWeaponDefenseDummy_Uzi, 0x318, 0x0, ASWeaponDefenseDummy, UObject,
                   NAME_SWeaponDefenseDummy_Uzi, NAME_SBase);
    REGISTER_CLASS(ASWeaponDefenseDummy_Shotgun, 0x324, 0x800, ASWeaponDefenseDummy, UObject,
                   NAME_SWeaponDefenseDummy_Shotgun, NAME_SBase);
    REGISTER_CLASS(ASWeaponDefense_Uzi, 0x43c, 0x4, ASWeaponDefense, UObject,
                   NAME_SWeaponDefense_Uzi, NAME_SBase);
    REGISTER_CLASS(ASRemoveSpyBulletInteraction, 0x368, 0x0, ASMateInteraction, UObject,
                   NAME_SRemoveSpyBulletInteraction, NAME_SBase);
    REGISTER_CLASS(ASBackPackInteraction, 0x36c, 0x0, ASMateInteraction, UObject,
                   NAME_SBackPackInteraction, NAME_SBase);
    REGISTER_CLASS(ASHealMateInteraction, 0x374, 0x0, ASMateInteraction, UObject,
                   NAME_SHealMateInteraction, NAME_SBase);
    REGISTER_CLASS(ASMateInteraction, 0x368, 0x800, ASInteractObject, UObject,
                   NAME_SMateInteraction, NAME_SBase);
    REGISTER_CLASS(ASGadBackPack, 0x37c, 0x4, ASGadget, UObject, NAME_SGadBackPack, NAME_SBase);
    REGISTER_CLASS(ASGadGasMask, 0x374, 0x4, ASGadget, UObject, NAME_SGadGasMask, NAME_SBase);
    REGISTER_CLASS(ASMinePoison, 0x39c, 0x0, ASMinePiegeSpy, UObject, NAME_SMinePoison, NAME_SBase);
    REGISTER_CLASS(ASImpactEffectShocker, 0x304, 0x0, ASImpactEffectBase, UObject,
                   NAME_SImpactEffectShocker, NAME_SBase);
    REGISTER_CLASS(ASImpactEffectShockerMetal, 0x304, 0x0, ASImpactEffectBase, UObject,
                   NAME_SImpactEffectShockerMetal, NAME_SBase);
    REGISTER_CLASS(ASWeaponDefense_Shotgun, 0x444, 0x4, ASWeaponDefense, UObject,
                   NAME_SWeaponDefense_Shotgun, NAME_SBase);
    REGISTER_CLASS(ASStickyCam, 0x3c0, 0x800, ASOrientableObject, UObject,
                   NAME_SStickyCam, NAME_SBase);
    REGISTER_CLASS(ASCamNetwork, 0x438, 0x800, ASStickyCam, UObject, NAME_SCamNetwork, NAME_SBase);
    REGISTER_CLASS(ASGadCamNetwork, 0x358, 0x4, ASGadget, UObject, NAME_SGadCamNetwork, NAME_SBase);
    REGISTER_CLASS(ASGadFlashBang, 0x354, 0x4, ASGadGrenLauncher, UObject,
                   NAME_SGadFlashBang, NAME_SBase);
    REGISTER_CLASS(ASGadChaffeGrenade, 0x354, 0x4, ASGadGrenLauncher, UObject,
                   NAME_SGadChaffeGrenade, NAME_SBase);
    REGISTER_CLASS(ASGadFlareLauncher, 0x354, 0x4, ASGadGrenLauncher, UObject,
                   NAME_SGadFlareLauncher, NAME_SBase);
    REGISTER_CLASS(ASGadFragGrenade, 0x354, 0x4, ASGadGrenLauncher, UObject,
                   NAME_SGadFragGrenade, NAME_SBase);
    REGISTER_CLASS(ASGadPhosphoLauncher, 0x354, 0x4, ASGadGrenLauncher, UObject,
                   NAME_SGadPhosphoLauncher, NAME_SBase);
    REGISTER_CLASS(ASGadSmokeGrenade, 0x354, 0x4, ASGadGrenLauncher, UObject,
                   NAME_SGadSmokeGrenade, NAME_SBase);
    REGISTER_CLASS(ASShareObjectInteraction, 0x380, 0x0, ASInteractObject, UObject,
                   NAME_SShareObjectInteraction, NAME_SBase);
    REGISTER_CLASS(ASExtincteur, 0x304, 0x800, AActor, UObject, NAME_SExtincteur, NAME_SBase);
    REGISTER_CLASS(ASMineProxInteraction, 0x364, 0x0, ASInteractObject, UObject,
                   NAME_SMineProxInteraction, NAME_SBase);
    REGISTER_CLASS(ASAmmoStockInteraction, 0x364, 0x0, ASInteractObject, UObject,
                   NAME_SAmmoStockInteraction, NAME_SBase);
    REGISTER_CLASS(ASMinePiegeSpy, 0x394, 0x800, ASMines, UObject, NAME_SMinePiegeSpy, NAME_SBase);
    REGISTER_CLASS(ASTazerEmitter, 0x308, 0x800, AEffects, UObject, NAME_STazerEmitter, NAME_SBase);
    REGISTER_CLASS(ASDouilleEmitter, 0x364, 0x0, AEmitter, UObject,
                   NAME_SDouilleEmitter, NAME_SBase);
    REGISTER_CLASS(ASFlashLight_FragGrenade, 0x314, 0x0, ASFlashLight, UObject,
                   NAME_SFlashLight_FragGrenade, NAME_SBase);
    REGISTER_CLASS(ASFlashLight, 0x30c, 0x0, ALight, UObject, NAME_SFlashLight, NAME_SBase);
    REGISTER_CLASS(ASExtincteurEmitter, 0x364, 0x0, AEmitter, UObject,
                   NAME_SExtincteurEmitter, NAME_SBase);
    REGISTER_CLASS(ASFlareCourseEmitter, 0x364, 0x0, AEmitter, UObject,
                   NAME_SFlareCourseEmitter, NAME_SBase);
    REGISTER_CLASS(ASFlareEmitter, 0x36c, 0x0, AEmitter, UObject, NAME_SFlareEmitter, NAME_SBase);
    REGISTER_CLASS(ASGoggle, 0x33c, 0x0, AActor, UObject, NAME_SGoggle, NAME_SBase);
    REGISTER_CLASS(ASAlarm, 0x360, 0x800, AActor, UObject, NAME_SAlarm, NAME_SBase);
    REGISTER_CLASS(ASAmbientSoundTrigger, 0x300, 0x800, ATriggers, UObject,
                   NAME_SAmbientSoundTrigger, NAME_SBase);
    REGISTER_CLASS(ASAmmoStock, 0x344, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SAmmoStock, NAME_SBase);
    REGISTER_CLASS(ASBasePawn, 0xb60, 0x804, APawn, UObject, NAME_SBasePawn, NAME_SBase);
    REGISTER_CLASS(ASBloodSplat, 0x488, 0x800, AProjector, UObject, NAME_SBloodSplat, NAME_SBase);
    REGISTER_CLASS(ASBombTargetObjectiveTrigger, 0x3f4, 0x800, ASObjectiveTrigger, UObject,
                   NAME_SBombTargetObjectiveTrigger, NAME_SBase);
    REGISTER_CLASS(ASCamera, 0x3c0, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SCamera, NAME_SBase);
    REGISTER_CLASS(ASChaffeEmitter, 0x364, 0x0, AEmitter, UObject, NAME_SChaffeEmitter, NAME_SBase);
    REGISTER_CLASS(ASComputerInteraction, 0x374, 0x800, ASInteractObject, UObject,
                   NAME_SComputerInteraction, NAME_SBase);
    REGISTER_CLASS(ASComputerObjectiveTrigger, 0x41c, 0x800, ASObjectiveTrigger, UObject,
                   NAME_SComputerObjectiveTrigger, NAME_SBase);
    REGISTER_CLASS(ASFireTrace, 0x314, 0x800, AEffects, UObject, NAME_SFireTrace, NAME_SBase);
    REGISTER_CLASS(ASFlag, 0x430, 0x800, ASObjectiveTrigger, UObject, NAME_SFlag, NAME_SBase);
    REGISTER_CLASS(ASFlagDropZone, 0x3ec, 0x800, ASObjectiveTrigger, UObject,
                   NAME_SFlagDropZone, NAME_SBase);
    REGISTER_CLASS(ASFlashBang, 0x364, 0x0, AEmitter, UObject, NAME_SFlashBang, NAME_SBase);
    REGISTER_CLASS(ASFragLaunchEmitter, 0x368, 0x0, AEmitter, UObject,
                   NAME_SFragLaunchEmitter, NAME_SBase);
    REGISTER_CLASS(ASGadBomb, 0x358, 0x4, ASGadget, UObject, NAME_SGadBomb, NAME_SBase);
    REGISTER_CLASS(ASGadget, 0x350, 0x804, AInventory, UObject, NAME_SGadget, NAME_SBase);
    REGISTER_CLASS(ASGadGrenLauncher, 0x354, 0x4, ASGadget, UObject,
                   NAME_SGadGrenLauncher, NAME_SBase);
    REGISTER_CLASS(ASGadMultiMinesLauncher, 0x428, 0x804, ASGadget, UObject,
                   NAME_SGadMultiMinesLauncher, NAME_SBase);
    REGISTER_CLASS(ASGadNoiseEmitter, 0x360, 0x4, ASGadget, UObject,
                   NAME_SGadNoiseEmitter, NAME_SBase);
    REGISTER_CLASS(ASGadStickyCam, 0x38c, 0x4, ASGadget, UObject, NAME_SGadStickyCam, NAME_SBase);
    REGISTER_CLASS(ASGadTazerLauncher, 0x368, 0x4, ASGadget, UObject,
                   NAME_SGadTazerLauncher, NAME_SBase);
    REGISTER_CLASS(ASGadTorche, 0x374, 0x804, ASGadget, UObject, NAME_SGadTorche, NAME_SBase);
    REGISTER_CLASS(ASGadTorcheLaser, 0x3a0, 0x804, ASGadget, UObject,
                   NAME_SGadTorcheLaser, NAME_SBase);
    REGISTER_CLASS(ASGameInfo, 0x4d4, 0x4, AGameInfo, UObject, NAME_SGameInfo, NAME_SBase);
    REGISTER_CLASS(ASGameMessages, 0x548, 0x0, ALocalMessage, UObject,
                   NAME_SGameMessages, NAME_SBase);
    REGISTER_CLASS(ASBasicGamePlayObject, 0x344, 0x800, AActor, UObject,
                   NAME_SBasicGamePlayObject, NAME_SBase);
    REGISTER_CLASS(ASGamePlayObject, 0x3c4, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SGamePlayObject, NAME_SBase);
    REGISTER_CLASS(ASGoggleBeam, 0x308, 0x800, AActor, UObject, NAME_SGoggleBeam, NAME_SBase);
    REGISTER_CLASS(ASGPOControl, 0x310, 0x800, AActor, UObject, NAME_SGPOControl, NAME_SBase);
    REGISTER_CLASS(ASGrenadeExplosion, 0x364, 0x0, AEmitter, UObject,
                   NAME_SGrenadeExplosion, NAME_SBase);
    REGISTER_CLASS(ASHud, 0x898, 0x8, AHUD, UObject, NAME_SHud, NAME_SBase);
    REGISTER_CLASS(ASInteractionManager, 0x340, 0x800, AActor, UObject,
                   NAME_SInteractionManager, NAME_SBase);
    REGISTER_CLASS(ASInteractObject, 0x364, 0x800, AActor, UObject,
                   NAME_SInteractObject, NAME_SBase);
    REGISTER_CLASS(ASInterrupteur, 0x37c, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SInterrupteur, NAME_SBase);
    REGISTER_CLASS(ASLANClientLink, 0x358, 0x8, AUdpLink, UObject, NAME_SLANClientLink, NAME_SBase);
    REGISTER_CLASS(ASLANServerLink, 0x368, 0x8, AUdpLink, UObject, NAME_SLANServerLink, NAME_SBase);
    REGISTER_CLASS(ASLaserBeam, 0x2fc, 0x800, AEffects, UObject, NAME_SLaserBeam, NAME_SBase);
    REGISTER_CLASS(ASLaserBeam_MineLaser, 0x308, 0x800, ASLaserBeam, UObject,
                   NAME_SLaserBeam_MineLaser, NAME_SBase);
    REGISTER_CLASS(ASLaserProjector, 0x47c, 0x0, AProjector, UObject,
                   NAME_SLaserProjector, NAME_SBase);
    REGISTER_CLASS(ASLaserTrigger, 0x388, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SLaserTrigger, NAME_SBase);
    REGISTER_CLASS(ASLeaveInteraction, 0x364, 0x0, ASInteractObject, UObject,
                   NAME_SLeaveInteraction, NAME_SBase);
    REGISTER_CLASS(USMatchInfo, 0xc4, 0x0, UMatchInfo, UObject, NAME_SMatchInfo, NAME_SBase);
    REGISTER_CLASS(ASMineLaser, 0x3e8, 0x800, ASMines, UObject, NAME_SMineLaser, NAME_SBase);
    REGISTER_CLASS(ASMineProx, 0x3b8, 0x800, ASMines, UObject, NAME_SMineProx, NAME_SBase);
    REGISTER_CLASS(ASMines, 0x36c, 0x800, ASBasicGamePlayObject, UObject, NAME_SMines, NAME_SBase);
    REGISTER_CLASS(ASMission, 0x388, 0x800, ASObjective, UObject, NAME_SMission, NAME_SBase);
    REGISTER_CLASS(ASMotionTrackingVision, 0x348, 0xc, AMotionTrackingVision, UObject,
                   NAME_SMotionTrackingVision, NAME_SBase);
    REGISTER_CLASS(ASMuzzleFlash, 0x2fc, 0x0, AActor, UObject, NAME_SMuzzleFlash, NAME_SBase);
    REGISTER_CLASS(ASMuzzleSticky, 0x300, 0x0, ASMuzzleFlash, UObject,
                   NAME_SMuzzleSticky, NAME_SBase);
    REGISTER_CLASS(ASNoiseEmitter, 0x394, 0x0, ASBasicGamePlayObject, UObject,
                   NAME_SNoiseEmitter, NAME_SBase);
    REGISTER_CLASS(ASObjective, 0x35c, 0x800, AActor, UObject, NAME_SObjective, NAME_SBase);
    REGISTER_CLASS(ASObjectiveTrigger, 0x3e8, 0x800, ASGamePlayObject, UObject,
                   NAME_SObjectiveTrigger, NAME_SBase);
    REGISTER_CLASS(ASOrientableObject, 0x3a8, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SOrientableObject, NAME_SBase);
    REGISTER_CLASS(ASPawnAttaque, 0xba4, 0x804, ASBasePawn, UObject, NAME_SPawnAttaque, NAME_SBase);
    REGISTER_CLASS(ASPAWNDEFENSE, 0xb80, 0x804, ASBasePawn, UObject, NAME_SPAWNDEFENSE, NAME_SBase);
    REGISTER_CLASS(ASPhosphoEmitter, 0x37c, 0x800, AEmitter, UObject,
                   NAME_SPhosphoEmitter, NAME_SBase);
    REGISTER_CLASS(ASPickupInteraction, 0x368, 0x800, ASInteractObject, UObject,
                   NAME_SPickupInteraction, NAME_SBase);
    REGISTER_CLASS(ASPlayerCam, 0x18f0, 0x0, AActor, UObject, NAME_SPlayerCam, NAME_SBase);
    REGISTER_CLASS(ASPlayerController, 0xc70, 0x800, APlayerController, UObject,
                   NAME_SPlayerController, NAME_SBase);
    REGISTER_CLASS(ASProjChaffe, 0x36c, 0x0, ASProjGrenade, UObject, NAME_SProjChaffe, NAME_SBase);
    REGISTER_CLASS(ASProjFlare, 0x35c, 0x0, ASProjGrenade, UObject, NAME_SProjFlare, NAME_SBase);
    REGISTER_CLASS(ASProjFlashBang, 0x35c, 0x0, ASProjGrenade, UObject,
                   NAME_SProjFlashBang, NAME_SBase);
    REGISTER_CLASS(ASProjFrag, 0x36c, 0x0, ASProjGrenade, UObject, NAME_SProjFrag, NAME_SBase);
    REGISTER_CLASS(ASProjGrenade, 0x354, 0x800, AProjectile, UObject,
                   NAME_SProjGrenade, NAME_SBase);
    REGISTER_CLASS(ASProjMarqueurSpy, 0x358, 0x0, ASBasicGamePlayObject, UObject,
                   NAME_SProjMarqueurSpy, NAME_SBase);
    REGISTER_CLASS(ASProjPhospho, 0x368, 0x0, ASProjGrenade, UObject,
                   NAME_SProjPhospho, NAME_SBase);
    REGISTER_CLASS(ASProjSmoke, 0x368, 0x0, ASProjGrenade, UObject, NAME_SProjSmoke, NAME_SBase);
    REGISTER_CLASS(ASRJ45Checker, 0x2fc, 0x0, AActor, UObject, NAME_SRJ45Checker, NAME_SBase);
    REGISTER_CLASS(ASSavedMove, 0x310, 0x0, AInfo, UObject, NAME_SSavedMove, NAME_SBase);
    REGISTER_CLASS(ASSmokeEmitter, 0x380, 0x0, AEmitter, UObject, NAME_SSmokeEmitter, NAME_SBase);
    REGISTER_CLASS(ASSmokeLaunchEmitter, 0x364, 0x0, AEmitter, UObject,
                   NAME_SSmokeLaunchEmitter, NAME_SBase);
    REGISTER_CLASS(ASSpyBulletLauncher, 0x368, 0x4, ASGadget, UObject,
                   NAME_SSpyBulletLauncher, NAME_SBase);
    REGISTER_CLASS(ASStickyCamEmitter, 0x390, 0x800, AEmitter, UObject,
                   NAME_SStickyCamEmitter, NAME_SBase);
    REGISTER_CLASS(ASTriggerInteraction, 0x380, 0x800, ASInteractObject, UObject,
                   NAME_STriggerInteraction, NAME_SBase);
    REGISTER_CLASS(ASTriggerLight, 0x32c, 0x800, ALight, UObject, NAME_STriggerLight, NAME_SBase);
    REGISTER_CLASS(ASVolumetricSensor, 0x37c, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SVolumetricSensor, NAME_SBase);
    REGISTER_CLASS(ASWeaponDefenseDummy, 0x318, 0x800, AActor, UObject,
                   NAME_SWeaponDefenseDummy, NAME_SBase);
    REGISTER_CLASS(ASWeapon, 0x37c, 0x804, AInventory, UObject, NAME_SWeapon, NAME_SBase);
    REGISTER_CLASS(ASWeaponAttaque, 0x3b0, 0x804, ASWeapon, UObject,
                   NAME_SWeaponAttaque, NAME_SBase);
    REGISTER_CLASS(ASWeaponDefense, 0x438, 0x4, ASWeapon, UObject, NAME_SWeaponDefense, NAME_SBase);
    REGISTER_CLASS(USPlayerProfile, 0xe4, 0x4, UObject, UObject, NAME_SPlayerProfile, NAME_SBase);
    REGISTER_CLASS(USXBoxLiveRef, 0xb8, 0x0, UObject, UObject, NAME_SXBoxLiveRef, NAME_SBase);
    REGISTER_CLASS(ASTeamInfo, 0x378, 0x800, ATeamInfo, UObject, NAME_STeamInfo, NAME_SBase);
    REGISTER_CLASS(ASFlashGen, 0x328, 0x800, ALight, UObject, NAME_SFlashGen, NAME_SBase);
    REGISTER_CLASS(ASZoneTips, 0x330, 0x0, AActor, UObject, NAME_SZoneTips, NAME_SBase);
    REGISTER_CLASS(ASInfirmary, 0x350, 0x0, ASBasicGamePlayObject, UObject,
                   NAME_SInfirmary, NAME_SBase);
    REGISTER_CLASS(ASLift, 0x510, 0x800, AMover, UObject, NAME_SLift, NAME_SBase);
    REGISTER_CLASS(ASLiftDoor, 0x4e8, 0x800, AMover, UObject, NAME_SLiftDoor, NAME_SBase);
    REGISTER_CLASS(ASMagicEvent, 0x318, 0x0, AActor, UObject, NAME_SMagicEvent, NAME_SBase);
    REGISTER_CLASS(USPersistentData, 0x1b8, 0x8, UPersistentData, UObject,
                   NAME_SPersistentData, NAME_SBase);
    REGISTER_CLASS(ASProjoFixe, 0x3bc, 0x800, ASOrientableObject, UObject,
                   NAME_SProjoFixe, NAME_SBase);
    REGISTER_CLASS(ASAnimatedMesh, 0x32c, 0x800, AActor, UObject, NAME_SAnimatedMesh, NAME_SBase);
    REGISTER_CLASS(USMapSettings, 0x80, 0x0, UObject, UObject, NAME_SMapSettings, NAME_SBase);
    REGISTER_CLASS(ASBombTargetInteraction, 0x374, 0x800, ASInteractObject, UObject,
                   NAME_SBombTargetInteraction, NAME_SBase);
    REGISTER_CLASS(ASSprinkler, 0x35c, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SSprinkler, NAME_SBase);
    REGISTER_CLASS(ASFlaque, 0x348, 0x800, ASBasicGamePlayObject, UObject,
                   NAME_SFlaque, NAME_SBase);
    REGISTER_CLASS(ASDisk, 0x408, 0x800, ASObjectiveTrigger, UObject, NAME_SDisk, NAME_SBase);
    REGISTER_CLASS(ASDamageVolume, 0x38c, 0x0, AVolume, UObject, NAME_SDamageVolume, NAME_SBase);
    REGISTER_CLASS(ASNotifyNoise, 0x304, 0x800, AActor, UObject, NAME_SNotifyNoise, NAME_SBase);
    REGISTER_CLASS(ASPresDetector, 0x394, 0x4, ASMines, UObject, NAME_SPresDetector, NAME_SBase);
    REGISTER_CLASS(ASFlagDropZoneInteraction, 0x368, 0x800, ASInteractObject, UObject,
                   NAME_SFlagDropZoneInteraction, NAME_SBase);
}
