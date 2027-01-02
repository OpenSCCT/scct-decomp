// cam_mode_settings.cpp -- AEPlayerCam: the kinds of camera and their settings in the configuration
#include "../../core/app_memory.h"
#include "../../core/app_strings.h"
#include "../../core/app_text.h"
#include "../../core/config_cache.h"
#include "../../core/config_cache_ini.h"
#include "../../core/platform_windows.h"
#include "player_cam.h"

// Which kinds of camera have their settings, and which are being loaded. The names are invented.
extern UBOOL GCamModeLoaded[34];   // 0x1122f1d8
extern UBOOL GCamModeLoading[34];  // 0x1122f150

// AEPlayerCam::GetCamModeEnumFromString: the kind of camera that a text names. The C++ block of the script class
// declares it.
ECamMode AEPlayerCam::GetCamModeEnumFromString(FString &text)
{
    TCHAR Buffer[256];
    TCHAR *Name = Buffer;
    appSprintf(Buffer, L"%s", *text);
    while (*Name == ' ' || *Name == '\t')
        Name++;
    INT Length = appStrlen(Name);
    for (INT i = 0; i < Length; i++) {
        if (Name[i] == ' ' || Name[i] == '\t') {
            Name[i] = 0;
            break;
        }
    }
    if (!appStricmp(Name, L"ECM_Walking"))
        return ECM_Walking;
    if (!appStricmp(Name, L"ECM_STWPeek"))
        return ECM_STWPeek;
    if (!appStricmp(Name, L"ECM_FirstPerson"))
        return ECM_FirstPerson;
    if (!appStricmp(Name, L"ECM_FirstPersonCr"))
        return ECM_FirstPersonCr;
    if (!appStricmp(Name, L"ECM_Grab"))
        return ECM_Grab;
    if (!appStricmp(Name, L"ECM_GrabFP"))
        return ECM_GrabFP;
    if (!appStricmp(Name, L"ECM_Carry"))
        return ECM_Carry;
    if (!appStricmp(Name, L"ECM_CarryCr"))
        return ECM_CarryCr;
    if (!appStricmp(Name, L"ECM_Throw"))
        return ECM_Throw;
    if (!appStricmp(Name, L"ECM_ThrowCr"))
        return ECM_ThrowCr;
    if (!appStricmp(Name, L"ECM_Sniping"))
        return ECM_Sniping;
    if (!appStricmp(Name, L"ECM_EEV"))
        return ECM_EEV;
    if (!appStricmp(Name, L"ECM_HSphere"))
        return ECM_HSphere;
    if (!appStricmp(Name, L"ECM_FSphere"))
        return ECM_FSphere;
    if (!appStricmp(Name, L"ECM_HOH"))
        return ECM_HOH;
    if (!appStricmp(Name, L"ECM_HOHFU"))
        return ECM_HOHFU;
    if (!appStricmp(Name, L"ECM_HOHFP"))
        return ECM_HOHFP;
    if (!appStricmp(Name, L"ECM_Rapel"))
        return ECM_Rapel;
    if (!appStricmp(Name, L"ECM_RapelFP"))
        return ECM_RapelFP;
    if (!appStricmp(Name, L"ECM_DoorPeekRight"))
        return ECM_DoorPeekRight;
    if (!appStricmp(Name, L"ECM_DoorPeekLeft"))
        return ECM_DoorPeekLeft;
    if (!appStricmp(Name, L"ECM_SplitJump"))
        return ECM_SplitJump;
    if (!appStricmp(Name, L"ECM_SplitJumpFP"))
        return ECM_SplitJumpFP;
    if (!appStricmp(Name, L"ECM_Vent"))
        return ECM_Vent;
    if (!appStricmp(Name, L"ECM_VentEEV"))
        return ECM_VentEEV;
    if (!appStricmp(Name, L"ECM_Dead"))
        return ECM_Dead;
    if (!appStricmp(Name, L"ECM_HOHFUFP"))
        return ECM_HOHFUFP;
    if (!appStricmp(Name, L"ECM_TeamShoulder"))
        return ECM_TeamShoulder;
    if (!appStricmp(Name, L"ECM_HangOver"))
        return ECM_HangOver;
    if (!appStricmp(Name, L"ECM_TomoeNage"))
        return ECM_TomoeNage;
    if (!appStricmp(Name, L"ECM_Shetland"))
        return ECM_Shetland;
    if (!appStricmp(Name, L"ECM_ShetAndSam"))
        return ECM_ShetAndSam;
    if (!appStricmp(Name, L"ECM_SplitJumpEEV"))
        return ECM_SplitJumpEEV;
    if (!appStricmp(Name, L"ECM_TeamShoulderSniping"))
        return ECM_TeamShoulderSniping;
    return (ECamMode)(ECM_TeamShoulderSniping + 1);
}

// AEPlayerCam::GetCamModeStringFromEnum: the name of a kind of camera. The C++ block of the script class declares it.
FString AEPlayerCam::GetCamModeStringFromEnum(ECamMode mode)
{
    if (mode == ECM_Walking)
        return L"ECM_Walking";
    if (mode == ECM_STWPeek)
        return L"ECM_STWPeek";
    if (mode == ECM_FirstPerson)
        return L"ECM_FirstPerson";
    if (mode == ECM_FirstPersonCr)
        return L"ECM_FirstPersonCr";
    if (mode == ECM_Grab)
        return L"ECM_Grab";
    if (mode == ECM_GrabFP)
        return L"ECM_GrabFP";
    if (mode == ECM_Carry)
        return L"ECM_Carry";
    if (mode == ECM_CarryCr)
        return L"ECM_CarryCr";
    if (mode == ECM_Throw)
        return L"ECM_Throw";
    if (mode == ECM_ThrowCr)
        return L"ECM_ThrowCr";
    if (mode == ECM_Sniping)
        return L"ECM_Sniping";
    if (mode == ECM_EEV)
        return L"ECM_EEV";
    if (mode == ECM_HSphere)
        return L"ECM_HSphere";
    if (mode == ECM_FSphere)
        return L"ECM_FSphere";
    if (mode == ECM_HOH)
        return L"ECM_HOH";
    if (mode == ECM_HOHFU)
        return L"ECM_HOHFU";
    if (mode == ECM_HOHFP)
        return L"ECM_HOHFP";
    if (mode == ECM_Rapel)
        return L"ECM_Rapel";
    if (mode == ECM_RapelFP)
        return L"ECM_RapelFP";
    if (mode == ECM_DoorPeekRight)
        return L"ECM_DoorPeekRight";
    if (mode == ECM_DoorPeekLeft)
        return L"ECM_DoorPeekLeft";
    if (mode == ECM_SplitJump)
        return L"ECM_SplitJump";
    if (mode == ECM_SplitJumpFP)
        return L"ECM_SplitJumpFP";
    if (mode == ECM_Vent)
        return L"ECM_Vent";
    if (mode == ECM_VentEEV)
        return L"ECM_VentEEV";
    if (mode == ECM_Dead)
        return L"ECM_Dead";
    if (mode == ECM_HOHFUFP)
        return L"ECM_HOHFUFP";
    if (mode == ECM_TeamShoulder)
        return L"ECM_TeamShoulder";
    if (mode == ECM_HangOver)
        return L"ECM_HangOver";
    if (mode == ECM_TomoeNage)
        return L"ECM_TomoeNage";
    if (mode == ECM_Shetland)
        return L"ECM_Shetland";
    if (mode == ECM_ShetAndSam)
        return L"ECM_ShetAndSam";
    if (mode == ECM_SplitJumpEEV)
        return L"ECM_SplitJumpEEV";
    if (mode == ECM_TeamShoulderSniping)
        return L"ECM_TeamShoulderSniping";
    return L"";
}

// AEPlayerCam::LoadCamMode: reads the settings of a kind of camera, after those of the kind that it starts from. The
// C++ block of the script class declares it.
UBOOL AEPlayerCam::LoadCamMode(ECamMode mode)
{
    if (GCamModeLoaded[mode])
        return 1;
    if (mode < 0 || mode >= 34)
        return 0;
    if (GCamModeLoading[mode]) {
        appMsgf(0, L"WARNING!\nRecursive loading of camera parameters: %s", *GetCamModeStringFromEnum(mode));
        return 0;
    }
    GCamModeLoading[mode] = 1;
    FString Key;
    FString *Value;
    FConfigSection *Section =
        GConfig->GetSectionPrivate(*GetCamModeStringFromEnum(mode), 0, 1, L"SplinterCell3Settings");
    if (Section) {
        Key = L"parent";
        Value = Section->Find(Key);
        if (Value) {
            ECamMode Parent = GetCamModeEnumFromString(*Value);
            if (LoadCamMode(Parent))
                appMemcpy(&m_camParam[mode], &m_camParam[Parent], sizeof(FECamParam));
        }
        Key = L"offset";
        Value = Section->Find(Key);
        if (Value) {
            Parse(**Value, L"nx=", m_camParam[mode].offset[0].X);
            Parse(**Value, L"ny=", m_camParam[mode].offset[0].Y);
            Parse(**Value, L"nz=", m_camParam[mode].offset[0].Z);
            Parse(**Value, L"sx=", m_camParam[mode].offset[1].X);
            Parse(**Value, L"sy=", m_camParam[mode].offset[1].Y);
            Parse(**Value, L"sz=", m_camParam[mode].offset[1].Z);
            Parse(**Value, L"tx=", m_camParam[mode].offset[2].X);
            Parse(**Value, L"ty=", m_camParam[mode].offset[2].Y);
            Parse(**Value, L"tz=", m_camParam[mode].offset[2].Z);
        }
        Key = L"Distance";
        Value = Section->Find(Key);
        if (Value) {
            Parse(**Value, L"n=", m_camParam[mode].Distance[0]);
            Parse(**Value, L"s=", m_camParam[mode].Distance[1]);
            Parse(**Value, L"t=", m_camParam[mode].Distance[2]);
        }
        Key = L"minYaw";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].minYaw);
        Key = L"maxYaw";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].maxYaw);
        Key = L"minPitch";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].minPitch);
        Key = L"maxPitch";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].maxPitch);
        Key = L"Damping";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].Damping);
        Key = L"interSpeed";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].interSpeed);
        Key = L"collInterSpeed";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].collInterSpeed);
        Key = L"targetXYSpeed";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].targetXYSpeed);
        Key = L"targetZSpeed";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].targetZSpeed);
        Key = L"twigX";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].twigX);
        Key = L"twigY";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].twigY);
        Key = L"twigZ";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].twigZ);
        Key = L"biasCut";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].biasCut);
        Key = L"biasSlope";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].biasSlope);
        Key = L"offsetSpeed";
        Value = Section->Find(Key);
        if (Value)
            Parse(**Value, L"v=", m_camParam[mode].offsetSpeed);
        Key = L"useAngles";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].useAngles = bValue;
        }
        Key = L"alignPawn";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].alignPawn = bValue;
        }
        Key = L"usePitchCurve";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].usePitchCurve = bValue;
        }
        Key = L"useCollTarget";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].useCollTarget = bValue;
        }
        Key = L"useCylColl";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].useCylColl = bValue;
        }
        Key = L"useColl";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].useColl = bValue;
        }
        Key = L"useVertTwig";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].useVertTwig = bValue;
        }
        Key = L"useHoriTwig";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].useHoriTwig = bValue;
        }
        Key = L"useCamFlag";
        Value = Section->Find(Key);
        if (Value) {
            UBOOL bValue;
            ParseUBOOL(**Value, L"v=", bValue);
            m_camParam[mode].useCamFlag = bValue;
        }
    }
    GCamModeLoading[mode] = 0;
    GCamModeLoaded[mode] = 1;
    return 1;
}
