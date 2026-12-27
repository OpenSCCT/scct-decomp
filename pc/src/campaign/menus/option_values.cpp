// option_values.cpp -- the options of the menus and the values that they can take
//
// The names are invented, apart from the keys of the titles.

#include "option_values.h"
#include "magma_interaction.h"
#include "../actor/pawns.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../engine/engine.h"
#include "../sound/audio_subsystem.h"

// COptionListener::OnValueChosen
void COptionListener::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
}

// COptionListener::OnValueCanceled
void COptionListener::OnValueCanceled(INT Index, INT LineNumber, const FString &Text)
{
}

// COptionListener::OnValueSelected
void COptionListener::OnValueSelected(INT Index, INT LineNumber, const FString &Text)
{
}

// COption::COption
COption::COption(UBOOL bInAll)
    : COptionListener(bInAll)
{
}

// COption::~COption
COption::~COption()
{
}

// COption::LoadSettings
void COption::LoadSettings(const FSessionSettings *Settings)
{
}

// COption::LoadOptions
void COption::LoadOptions(const FSessionOptions *Options)
{
}

// COption::Store
bool COption::Store(FSessionOptions *Options)
{
    return false;
}

// COption::OnValueCanceled
void COption::OnValueCanceled(INT Index, INT LineNumber, const FString &Text)
{
}

// CSessionNameOption::SetName
void CSessionNameOption::SetName(const TCHAR *InName)
{
    appStrncpy(Name, InName, 20);
}

// CSessionMapOption::GetIndex
INT CSessionMapOption::GetIndex()
{
    return Index;
}

// COption::OnValueChosen
void COption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    if (List)
        List->Refresh();
}

// CSessionNameOption::CSessionNameOption
CSessionNameOption::CSessionNameOption(UBOOL bInAll)
    : COption(bInAll)
{
    appMemzero(Name, sizeof(Name));
    appStrcpy(Name, L"DEFAULTSESSION");
}

// CSessionNameOption::SelectNext
void CSessionNameOption::SelectNext()
{
}

// CSessionNameOption::SelectPrevious
void CSessionNameOption::SelectPrevious()
{
}

// CSessionNameOption::ToProfile
void CSessionNameOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionNameOption::LoadOptions
void CSessionNameOption::LoadOptions(const FSessionOptions *Options)
{
    appStrcpy(Name, Options->Name);
}

// CSessionNameOption::LoadSettings
void CSessionNameOption::LoadSettings(const FSessionSettings *Settings)
{
    appStrcpy(Name, Settings->Name);
}

// CSessionNameOption::Store
bool CSessionNameOption::Store(FSessionOptions *Options)
{
    appStrcpy(Options->Name, Name);
    return true;
}

// CSessionNameOption::OnValueCanceled
void CSessionNameOption::OnValueCanceled(INT Index, INT LineNumber, const FString &Text)
{
    List->GetManager()->SetTyping(false);
}

// CSessionMapOption::ToProfile
void CSessionMapOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionMapOption::SetMode
void CSessionMapOption::SetMode(INT InMode)
{
    Mode = InMode;
    if (List)
        FromProfile(List->GetManager()->Profile);
}

// CSessionMapOption::OnValueChosen
void CSessionMapOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    this->Index = Index;
    if (List)
        List->Refresh();
}

// CSessionDifficultyOption::CSessionDifficultyOption
CSessionDifficultyOption::CSessionDifficultyOption(UBOOL bInAll)
    : COption(bInAll)
{
    Difficulty = 1;
    if (bAll)
        Difficulty = 0;
}

// CSessionDifficultyOption::SelectNext
void CSessionDifficultyOption::SelectNext()
{
    Difficulty++;
    if (Difficulty == 4)
        Difficulty = bAll ? 0 : 1;
}

// CSessionDifficultyOption::SelectPrevious
void CSessionDifficultyOption::SelectPrevious()
{
    Difficulty--;
    if (Difficulty == 0)
        Difficulty = 4 - (bAll ? 0 : 1);
    else if (Difficulty < 0)
        Difficulty = 4 - 1;
}

// CSessionDifficultyOption::FromProfile
void CSessionDifficultyOption::FromProfile(CPlayerProfile *Profile)
{
}

// CSessionDifficultyOption::ToProfile
void CSessionDifficultyOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionDifficultyOption::LoadOptions
void CSessionDifficultyOption::LoadOptions(const FSessionOptions *Options)
{
    Difficulty = Options->Difficulty;
}

// CSessionDifficultyOption::LoadSettings
void CSessionDifficultyOption::LoadSettings(const FSessionSettings *Settings)
{
    INT NewDifficulty = Settings->Difficulty;
    if (NewDifficulty > 0 && NewDifficulty < 4)
        Difficulty = NewDifficulty;
}

// CSessionDifficultyOption::Store
bool CSessionDifficultyOption::Store(FSessionOptions *Options)
{
    Options->Difficulty = Difficulty;
    return true;
}

// CSessionDifficultyOption::OnValueChosen
void CSessionDifficultyOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    Difficulty = Index + (bAll ? 0 : 1);
    if (List)
        List->Refresh();
}

// CSessionPrivateOption::CSessionPrivateOption
CSessionPrivateOption::CSessionPrivateOption()
    : COption(0), bPrivate(false)
{
}

// CSessionPrivateOption::SelectNext
void CSessionPrivateOption::SelectNext()
{
    bPrivate = !bPrivate;
}

// CSessionPrivateOption::SelectPrevious
void CSessionPrivateOption::SelectPrevious()
{
    bPrivate = !bPrivate;
}

// CSessionPrivateOption::FromProfile
void CSessionPrivateOption::FromProfile(CPlayerProfile *Profile)
{
}

// CSessionPrivateOption::ToProfile
void CSessionPrivateOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionPrivateOption::LoadOptions
void CSessionPrivateOption::LoadOptions(const FSessionOptions *Options)
{
    bPrivate = Options->bPrivate == 1;
}

// CSessionPrivateOption::Store
bool CSessionPrivateOption::Store(FSessionOptions *Options)
{
    Options->bPrivate = bPrivate;
    return true;
}

// CSessionPrivateOption::LoadSettings
void CSessionPrivateOption::LoadSettings(const FSessionSettings *Settings)
{
    bPrivate = Settings->bPrivate == 1;
}

// CSessionPrivateOption::OnValueChosen
void CSessionPrivateOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
}

// CSessionLanguageOption::CSessionLanguageOption
CSessionLanguageOption::CSessionLanguageOption(UBOOL bInAll)
    : COption(bInAll)
{
    Language = 1;
    if (bAll)
        Language = 0;
}

// CSessionLanguageOption::SelectNext
void CSessionLanguageOption::SelectNext()
{
    Language++;
    if (Language == 10)
        Language = bAll ? 0 : 1;
}

// CSessionLanguageOption::SelectPrevious
void CSessionLanguageOption::SelectPrevious()
{
    Language--;
    if (Language == 0)
        Language = 10 - (bAll ? 0 : 1);
    else if (Language < 0)
        Language = 10 - 1;
}

// CSessionLanguageOption::FromProfile
void CSessionLanguageOption::FromProfile(CPlayerProfile *Profile)
{
}

// CSessionLanguageOption::ToProfile
void CSessionLanguageOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionLanguageOption::LoadOptions
void CSessionLanguageOption::LoadOptions(const FSessionOptions *Options)
{
    Language = Options->Language;
}

// CSessionLanguageOption::LoadSettings
void CSessionLanguageOption::LoadSettings(const FSessionSettings *Settings)
{
    INT NewLanguage = Settings->Language;
    if (NewLanguage > 0 && NewLanguage < 10)
        Language = NewLanguage;
}

// CSessionLanguageOption::Store
bool CSessionLanguageOption::Store(FSessionOptions *Options)
{
    Options->Language = Language;
    return true;
}

// CSessionLanguageOption::OnValueChosen
void CSessionLanguageOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    Language = Index + (bAll ? 0 : 1);
    if (List)
        List->Refresh();
}

// CSessionVoiceOption::FromProfile
void CSessionVoiceOption::FromProfile(CPlayerProfile *Profile)
{
}

// CSessionVoiceOption::ToProfile
void CSessionVoiceOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionVoiceOption::LoadOptions
void CSessionVoiceOption::LoadOptions(const FSessionOptions *Options)
{
    Value = Options->Voice;
}

// CSessionVoiceOption::LoadSettings
void CSessionVoiceOption::LoadSettings(const FSessionSettings *Settings)
{
    Value = Settings->Voice != 0;
}

// CSessionVoiceOption::Store
bool CSessionVoiceOption::Store(FSessionOptions *Options)
{
    Options->Voice = Value;
    return true;
}

// CSessionFriendlyFireOption::FromProfile
void CSessionFriendlyFireOption::FromProfile(CPlayerProfile *Profile)
{
}

// CSessionFriendlyFireOption::ToProfile
void CSessionFriendlyFireOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionFriendlyFireOption::LoadOptions
void CSessionFriendlyFireOption::LoadOptions(const FSessionOptions *Options)
{
    Value = Options->FriendlyFire;
}

// CSessionFriendlyFireOption::LoadSettings
void CSessionFriendlyFireOption::LoadSettings(const FSessionSettings *Settings)
{
    Value = Settings->FriendlyFire != 0;
}

// CSessionFriendlyFireOption::Store
bool CSessionFriendlyFireOption::Store(FSessionOptions *Options)
{
    Options->FriendlyFire = Value;
    return true;
}

// CSessionModeOption::CSessionModeOption
CSessionModeOption::CSessionModeOption(UBOOL bInAll)
    : COption(bInAll), Mode(2), MapOption(0)
{
    if (bAll)
        Mode = 0;
}

// CSessionModeOption::SelectNext
void CSessionModeOption::SelectNext()
{
    Mode++;
    if (Mode == 4)
        Mode = bAll ? 0 : 1;
    UpdateMaps();
}

// CSessionModeOption::SelectPrevious
void CSessionModeOption::SelectPrevious()
{
    Mode--;
    if (Mode == 0)
        Mode = 4 - (bAll ? 0 : 1);
    else if (Mode < 0)
        Mode = 3;
    UpdateMaps();
}

// CSessionModeOption::FromProfile
void CSessionModeOption::FromProfile(CPlayerProfile *Profile)
{
    UpdateMaps();
}

// CSessionModeOption::ToProfile
void CSessionModeOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionModeOption::LoadSettings
void CSessionModeOption::LoadSettings(const FSessionSettings *Settings)
{
    INT NewMode = Settings->Mode;
    if (NewMode > 0 && NewMode < 4) {
        Mode = NewMode;
        UpdateMaps();
    }
}

// CSessionModeOption::LoadOptions
void CSessionModeOption::LoadOptions(const FSessionOptions *Options)
{
    Mode = Options->Mode;
    UpdateMaps();
}

// CSessionModeOption::Store
bool CSessionModeOption::Store(FSessionOptions *Options)
{
    Options->Mode = Mode;
    return true;
}

// CSessionModeOption::OnValueChosen
void CSessionModeOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    if (bAll) {
        if (Index == 0)
            Mode = 0;
        else
            Mode = Index + 1;
    } else
        Mode = Index + 2;
    UpdateMaps();
    if (List)
        List->Refresh();
}

// CNumberOption::CNumberOption
CNumberOption::CNumberOption(INT InMin, INT InMax, INT InStep, UBOOL bInAll)
    : COption(bInAll), Min(InMin), Max(InMax), Step(InStep), Number(InMin)
{
    if (bAll)
        Number--;
}

// CNumberOption::OnValueCanceled
void CNumberOption::OnValueCanceled(INT Index, INT LineNumber, const FString &Text)
{
}

// CNumberOption::SelectNext
void CNumberOption::SelectNext()
{
    Number += Step;
    if (Number > Max)
        Number = bAll ? Min - 1 : Min;
}

// CNumberOption::SelectPrevious
void CNumberOption::SelectPrevious()
{
    Number -= Step;
    if (Number < Min - 1)
        Number = Max;
    else if (Number < Min)
        Number = bAll ? Number : Max;
}

// CYesNoOption::CYesNoOption
CYesNoOption::CYesNoOption(UBOOL bInAll)
    : COption(bInAll), Value(0)
{
    if (bAll)
        Value = -1;
}

// CYesNoOption::OnValueCanceled
void CYesNoOption::OnValueCanceled(INT Index, INT LineNumber, const FString &Text)
{
}

// CYesNoOption::SelectNext
void CYesNoOption::SelectNext()
{
    Value++;
    if (Value >= 2)
        Value = bAll ? -1 : 0;
    if (List->GetManager()->GetAudio()) {
        if (Value)
            List->GetManager()->GetAudio()->PlaySound(List->GetManager()->GetController()->Pawn,
                                                      List->GetManager()->GetInteraction()->m_sndYes, 3, 0, 0, 0, 0);
        else
            List->GetManager()->GetAudio()->PlaySound(List->GetManager()->GetController()->Pawn,
                                                      List->GetManager()->GetInteraction()->m_sndNo, 3, 0, 0, 0, 0);
    }
}

// CYesNoOption::SelectPrevious
void CYesNoOption::SelectPrevious()
{
    Value--;
    if (Value < 0)
        Value = bAll ? -1 : 1;
    else if (Value < -1)
        Value = 1;
}

// CYesNoOption::OnValueChosen
void CYesNoOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    Value = bAll ? Index - 1 : Index;
    if (List)
        List->Refresh();
}

// CControllerVibrationOption::FromProfile
void CControllerVibrationOption::FromProfile(CPlayerProfile *Profile)
{
    Value = 0;
}

// CControllerVibrationOption::ToProfile
void CControllerVibrationOption::ToProfile(CPlayerProfile *Profile)
{
}

// CControllerInvertLookOption::FromProfile
void CControllerInvertLookOption::FromProfile(CPlayerProfile *Profile)
{
    Value = 0;
}

// CControllerInvertLookOption::ToProfile
void CControllerInvertLookOption::ToProfile(CPlayerProfile *Profile)
{
}

// CControllerAimingSensitivityOption::FromProfile
void CControllerAimingSensitivityOption::FromProfile(CPlayerProfile *Profile)
{
}

// CControllerAimingSensitivityOption::ToProfile
void CControllerAimingSensitivityOption::ToProfile(CPlayerProfile *Profile)
{
}

// CBrightnessOption::FromProfile
void CBrightnessOption::FromProfile(CPlayerProfile *Profile)
{
    Number = Max;
}

// CBrightnessOption::ToProfile
void CBrightnessOption::ToProfile(CPlayerProfile *Profile)
{
}

// CContrastOption::FromProfile
void CContrastOption::FromProfile(CPlayerProfile *Profile)
{
    Number = Max;
}

// CContrastOption::ToProfile
void CContrastOption::ToProfile(CPlayerProfile *Profile)
{
}

// CVoiceThroughSpeakersOption::FromProfile
void CVoiceThroughSpeakersOption::FromProfile(CPlayerProfile *Profile)
{
    Value = 0;
}

// CVoiceThroughSpeakersOption::ToProfile
void CVoiceThroughSpeakersOption::ToProfile(CPlayerProfile *Profile)
{
}

// CVoiceMaskingOption::FromProfile
void CVoiceMaskingOption::FromProfile(CPlayerProfile *Profile)
{
    Value = 0;
}

// CVoiceMaskingOption::ToProfile
void CVoiceMaskingOption::ToProfile(CPlayerProfile *Profile)
{
}

// CAppearOfflineOption::FromProfile
void CAppearOfflineOption::FromProfile(CPlayerProfile *Profile)
{
    Value = 0;
}

// CAppearOfflineOption::ToProfile
void CAppearOfflineOption::ToProfile(CPlayerProfile *Profile)
{
}

// CQuickMatchVoiceOption::FromProfile
void CQuickMatchVoiceOption::FromProfile(CPlayerProfile *Profile)
{
    Value = 0;
}

// CQuickMatchVoiceOption::ToProfile
void CQuickMatchVoiceOption::ToProfile(CPlayerProfile *Profile)
{
}

// CQuickMatchModeOption::FromProfile
void CQuickMatchModeOption::FromProfile(CPlayerProfile *Profile)
{
}

// CQuickMatchModeOption::ToProfile
void CQuickMatchModeOption::ToProfile(CPlayerProfile *Profile)
{
}

// CVoiceDetectionOption::FromProfile
void CVoiceDetectionOption::FromProfile(CPlayerProfile *Profile)
{
    Value = 0;
}

// CVoiceDetectionOption::ToProfile
void CVoiceDetectionOption::ToProfile(CPlayerProfile *Profile)
{
}

// CVolumeOption::FromProfile
void CVolumeOption::FromProfile(CPlayerProfile *Profile)
{
    Number = Max;
}

// CVolumeOption::ToProfile
void CVolumeOption::ToProfile(CPlayerProfile *Profile)
{
}

// CShowCommunicationsOption::FromProfile
void CShowCommunicationsOption::FromProfile(CPlayerProfile *Profile)
{
    Value = 0;
}

// CShowCommunicationsOption::ToProfile
void CShowCommunicationsOption::ToProfile(CPlayerProfile *Profile)
{
}

// CVoiceSensitivityOption::FromProfile
void CVoiceSensitivityOption::FromProfile(CPlayerProfile *Profile)
{
    Number = Min;
}

// CVoiceSensitivityOption::ToProfile
void CVoiceSensitivityOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionPasswordOption::CSessionPasswordOption
CSessionPasswordOption::CSessionPasswordOption(UBOOL bInAll)
    : COption(1)
{
    appMemzero(Password, sizeof(Password));
    appStrcpy(Password, L"");
}

// CSessionPasswordOption::SelectNext
void CSessionPasswordOption::SelectNext()
{
}

// CSessionPasswordOption::SelectPrevious
void CSessionPasswordOption::SelectPrevious()
{
}

// CSessionPasswordOption::FromProfile
void CSessionPasswordOption::FromProfile(CPlayerProfile *Profile)
{
}

// CSessionPasswordOption::ToProfile
void CSessionPasswordOption::ToProfile(CPlayerProfile *Profile)
{
}

// CSessionPasswordOption::LoadOptions
// BUG: this copies the name of the session, not its password
void CSessionPasswordOption::LoadOptions(const FSessionOptions *Options)
{
    appStrcpy(Password, Options->Name);
}

// CSessionPasswordOption::LoadSettings
void CSessionPasswordOption::LoadSettings(const FSessionSettings *Settings)
{
    appStrcpy(Password, Settings->Password);
}

// CSessionPasswordOption::Store
bool CSessionPasswordOption::Store(FSessionOptions *Options)
{
    appStrcpy(Options->Password, Password);
    return true;
}

// CSessionPasswordOption::OnValueCanceled
void CSessionPasswordOption::OnValueCanceled(INT Index, INT LineNumber, const FString &Text)
{
    List->GetManager()->SetTyping(false);
}

// CSessionPasswordOption::SetPassword
void CSessionPasswordOption::SetPassword(const TCHAR *Text)
{
    INT Length = appStrlen(Text);
    appMemzero(Password, sizeof(Password));
    for (INT i = 0; i < Length; i++) {
        Password[i] = appToUpper(Text[i]);
        if (i >= 15)
            break;
    }
}

// CSessionNameOption::OnValueChosen
void CSessionNameOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    List->GetManager()->SetTyping(false);
    SetName(*Text);
    if (List)
        List->Refresh();
}

// CSessionMapOption::SelectNext
void CSessionMapOption::SelectNext()
{
    if (Index < Maps.Num())
        Index++;
    else
        Index = 0;
}

// CSessionMapOption::SelectPrevious
void CSessionMapOption::SelectPrevious()
{
    INT OldIndex = Index;
    if (OldIndex <= 0)
        OldIndex = Maps.Num();
    Index = OldIndex - 1;
}

// CSessionMapOption::LoadSettings
void CSessionMapOption::LoadSettings(const FSessionSettings *Settings)
{
    Index = 0;
    for (INT i = 0; i < Maps.Num(); i++) {
        if (Maps(i) == Settings->MapId) {
            Index = i;
            break;
        }
    }
}

// CSessionMapOption::Store
bool CSessionMapOption::Store(FSessionOptions *Options)
{
    if (Index < Maps.Num())
        Options->MapId = Maps(Index);
    return true;
}

// CNumberOption::OnValueChosen
void CNumberOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    if (bAll
        && appStricmp(*Text, Localize(L"OPTIONSVALUE", L"OptionAll", L"Localization\\PreGameMenus", 0, 0, 1)) == 0)
        Number = Min - 1;
    else
        Number = appAtoi(*Text);
    if (List->GetManager()->GetAudio())
        List->GetManager()->GetAudio()->PlaySound(List->GetManager()->GetController()->Pawn,
                                                  List->GetManager()->GetInteraction()->m_sndSelectPopUp, 3, 0, 0, 0, 0);
    if (List)
        List->Refresh();
}

// CSessionPasswordOption::OnValueChosen
void CSessionPasswordOption::OnValueChosen(INT Index, INT LineNumber, const FString &Text)
{
    List->GetManager()->SetTyping(false);
    SetPassword(*Text);
    if (List)
        List->Refresh();
}

// CSessionMapOption::LoadOptions
void CSessionMapOption::LoadOptions(const FSessionOptions *Options)
{
    Index = 0;
    Maps.Empty();
    if (List)
        FromProfile(List->GetManager()->Profile);
    for (INT i = 0; i < Maps.Num(); i++) {
        if (Maps(i) == Options->MapId) {
            Index = i;
            break;
        }
    }
}

// CSessionNameOption::Edit
void CSessionNameOption::Edit()
{
    List->GetManager()->SetTyping(true);
    FString Text(Name);
    if (List)
        List->AskText(Text, 19, this);
}

// CSessionNameOption::FromProfile
void CSessionNameOption::FromProfile(CPlayerProfile *Profile)
{
    FString ProfileName;
    if (List)
        ProfileName = List->GetManager()->ProfileName;
    if (appStricmp(*ProfileName, L"") == 0)
        ProfileName = L"SAMFISHER";
    appStrncpy(Name, *ProfileName, 19);
}

// CSessionNameOption::GetTitle
FString CSessionNameOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"SessionName", L"Localization\\PreGameMenus", 0, 0,
                            1));
}

// CSessionNameOption::GetValue
FString CSessionNameOption::GetValue()
{
    return FString(Name);
}

// CSessionMapOption::CSessionMapOption
CSessionMapOption::CSessionMapOption(UBOOL bInAll)
    : COption(bInAll), Index(0), Mode(0)
{
    if (bAll)
        Maps.AddItem(-1);
}

// CSessionMapOption::GetTitle
FString CSessionMapOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"SessionMission", L"Localization\\PreGameMenus", 0,
                            0, 1));
}

// GetMapTitle
FString GetMapTitle(INT MapId, UBOOL bAll)
{
    CMapInfo *Map = GMapList.Find(MapId);
    if (Map) {
        FString FileTitle = Map->GetName();
        const TCHAR *Title = 0;
        if (FileTitle.Len() != 0)
            Title = Localize(L"GENERAL", L"MapName", *FileTitle, 0, 1, 1);
        if (!Title || appStrlen(Title) == 0)
            Title = *Map->FileName;
        return FString(Title);
    }
    return FString(Localize(L"OPTIONSVALUE", bAll ? L"OptionAll" : L"OptionUnknown",
                            L"Localization\\PreGameMenus", 0, 0, 1));
}

// CSessionDifficultyOption::GetTitle
FString CSessionDifficultyOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"SessionDifficulty", L"Localization\\PreGameMenus",
                            0, 0, 1));
}

// GetDifficultyName
FString GetDifficultyName(INT Difficulty, UBOOL bAll)
{
    if (Difficulty > 0 && Difficulty < 4)
        return FString(Localize(L"OPTIONSVALUE", *FString::Printf(L"Difficulty[%i]", Difficulty),
                                L"Localization\\PreGameMenus", 0, 0, 1));
    return FString(Localize(L"OPTIONSVALUE", bAll ? L"OptionAll" : L"OptionUnknown",
                            L"Localization\\PreGameMenus", 0, 0, 1));
}

// CSessionPrivateOption::GetTitle
FString CSessionPrivateOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"SessionPrivate", L"Localization\\PreGameMenus", 0,
                            0, 1));
}

// GetYesNoName
FString GetYesNoName(UBOOL bYes)
{
    return FString(Localize(L"OPTIONSVALUE", bYes ? L"OptionYes" : L"OptionNo",
                            L"Localization\\PreGameMenus", 0, 0, 1));
}

// CSessionLanguageOption::GetTitle
FString CSessionLanguageOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"SessionLanguage", L"Localization\\PreGameMenus", 0,
                            0, 1));
}

// GetLanguageName
FString GetLanguageName(INT Language, UBOOL bAll)
{
    if (Language > 0 && Language < 10)
        return FString(Localize(L"OPTIONSVALUE", *FString::Printf(L"Language[%i]", Language),
                                L"Localization\\PreGameMenus", 0, 0, 1));
    return FString(Localize(L"OPTIONSVALUE", bAll ? L"OptionAll" : L"OptionUnknown",
                            L"Localization\\PreGameMenus", 0, 0, 1));
}

// CSessionVoiceOption::GetTitle
FString CSessionVoiceOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"SessionVoice", L"Localization\\PreGameMenus", 0, 0,
                            1));
}

// CSessionFriendlyFireOption::GetTitle
FString CSessionFriendlyFireOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"SessionFriendlyFire", L"Localization\\PreGameMenus",
                            0, 0, 1));
}

// CSessionModeOption::GetTitle
FString CSessionModeOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"SessionMode", L"Localization\\PreGameMenus", 0, 0,
                            1));
}

// GetModeName
FString GetModeName(INT Mode, UBOOL bAll)
{
    if (Mode > 0 && Mode < 4)
        return FString(Localize(L"OPTIONSVALUE", *FString::Printf(L"Mode[%i]", Mode),
                                L"Localization\\PreGameMenus", 0, 0, 1));
    return FString(Localize(L"OPTIONSVALUE", bAll ? L"OptionAll" : L"OptionUnknown",
                            L"Localization\\PreGameMenus", 0, 0, 1));
}

// GetNumberName
FString GetNumberName(INT Number, UBOOL bAll)
{
    if (bAll)
        return FString(Localize(L"OPTIONSVALUE", L"OptionAll", L"Localization\\PreGameMenus", 0, 0,
                                1));
    return FString(*FString::Printf(L"%i", Number));
}

// GetYesNoAllName
FString GetYesNoAllName(UBOOL bYes, UBOOL bAll)
{
    return FString(Localize(L"OPTIONSVALUE",
                            bAll ? L"OptionAll" : bYes ? L"OptionYes" : L"OptionNo",
                                L"Localization\\PreGameMenus", 0, 0, 1));
}

// CControllerVibrationOption::GetTitle
FString CControllerVibrationOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"ControllerVibration", L"Localization\\PreGameMenus",
                            0, 0, 1));
}

// CControllerInvertLookOption::GetTitle
FString CControllerInvertLookOption::GetTitle()
{
    if (bVertical)
        return FString(Localize(L"OPTIONSTITLE", L"ControllerInvertLook",
                                L"Localization\\PreGameMenus", 0, 0, 1));
    return FString(
        Localize(L"OPTIONSTITLE", L"ControllerInvertLookSide", L"Localization\\PreGameMenus", 0, 0,
                 1));
}

// CControllerAimingSensitivityOption::GetTitle
FString CControllerAimingSensitivityOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"ControllerAimingSensitivity",
                            L"Localization\\PreGameMenus", 0, 0, 1));
}

// CBrightnessOption::GetTitle
FString CBrightnessOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"Brightness", L"Localization\\PreGameMenus", 0, 0,
                            1));
}

// CContrastOption::GetTitle
FString CContrastOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"Contrast", L"Localization\\PreGameMenus", 0, 0, 1));
}

// CVoiceThroughSpeakersOption::GetTitle
FString CVoiceThroughSpeakersOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"VoiceThroughSpeakers",
                            L"Localization\\PreGameMenus", 0, 0, 1));
}

// CVoiceMaskingOption::GetTitle
FString CVoiceMaskingOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"VoiceMasking", L"Localization\\PreGameMenus", 0, 0,
                            1));
}

// CAppearOfflineOption::GetTitle
FString CAppearOfflineOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"AppearOffline", L"Localization\\PreGameMenus", 0, 0,
                            1));
}

// CQuickMatchVoiceOption::GetTitle
FString CQuickMatchVoiceOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"QuickMatchVoice", L"Localization\\PreGameMenus", 0,
                            0, 1));
}

// CQuickMatchModeOption::GetTitle
FString CQuickMatchModeOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"QuickMatchMode", L"Localization\\PreGameMenus", 0,
                            0, 1));
}

// CVoiceDetectionOption::GetTitle
FString CVoiceDetectionOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"VoiceDetection", L"Localization\\PreGameMenus", 0,
                            0, 1));
}

// CVolumeOption::GetTitle
FString CVolumeOption::GetTitle()
{
    switch (Volume) {
    case VOLUME_MUSIC:
        return FString(Localize(L"OPTIONSTITLE", L"MusicVolume", L"Localization\\PreGameMenus", 0,
                                0, 1));
    case VOLUME_AMBIENT:
        return FString(Localize(L"OPTIONSTITLE", L"AmbientVolume", L"Localization\\PreGameMenus",
                                0, 0, 1));
    case VOLUME_SOUND_EFFECTS:
        return FString(Localize(L"OPTIONSTITLE", L"SoundEffectsVolume",
                                L"Localization\\PreGameMenus", 0, 0, 1));
    case VOLUME_VOICE:
        return FString(Localize(L"OPTIONSTITLE", L"VoiceVolume", L"Localization\\PreGameMenus", 0,
                                0, 1));
    }
    return FString(Localize(L"OPTIONSTITLE", L"OptionUnknown", L"Localization\\PreGameMenus", 0, 0,
                            1));
}

// CShowCommunicationsOption::GetTitle
FString CShowCommunicationsOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"ShowCommunications", L"Localization\\PreGameMenus",
                            0, 0, 1));
}

// CVoiceSensitivityOption::GetTitle
FString CVoiceSensitivityOption::GetTitle()
{
    return FString(Localize(L"OPTIONSTITLE", L"VoiceSensitivity", L"Localization\\PreGameMenus", 0,
                            0, 1));
}

// CSessionPasswordOption::Edit
void CSessionPasswordOption::Edit()
{
    List->GetManager()->SetTyping(true);
    FString Text(Password);
    if (List)
        List->AskText(Text, 15, this);
}

// CSessionPasswordOption::GetTitle
FString CSessionPasswordOption::GetTitle()
{
    return FString(Localize(L"AuthenticationMenu", L"PasswordCaption", L"Localization\\PreGame_PC",
                            0, 0, 1));
}

// CSessionPasswordOption::GetValue
FString CSessionPasswordOption::GetValue()
{
    return FString(Password);
}

// CSessionMapOption::GetValue
FString CSessionMapOption::GetValue()
{
    INT MapId = 0;
    if (Index < Maps.Num())
        MapId = Maps(Index);
    return GetMapTitle(MapId, bAll);
}

// CSessionDifficultyOption::GetValue
FString CSessionDifficultyOption::GetValue()
{
    return GetDifficultyName(Difficulty, bAll);
}

// CSessionPrivateOption::GetValue
FString CSessionPrivateOption::GetValue()
{
    return GetYesNoName(bPrivate);
}

// CSessionLanguageOption::GetValue
FString CSessionLanguageOption::GetValue()
{
    return GetLanguageName(Language, bAll);
}

// CSessionModeOption::GetValue
FString CSessionModeOption::GetValue()
{
    return GetModeName(Mode, bAll);
}

// CNumberOption::GetValue
FString CNumberOption::GetValue()
{
    return GetNumberName(Number, bAll);
}

// CYesNoOption::GetValue
FString CYesNoOption::GetValue()
{
    return GetYesNoAllName(Value == 1, Value != 1 && Value != 0);
}

// CSessionMapOption::FromProfile
void CSessionMapOption::FromProfile(CPlayerProfile *Profile)
{
    Maps.Empty();
    if (bAll)
        Maps.AddItem(-1);
    Index = 0;
    if (bAll) {
        TArray<CMapInfo *> CoopMaps;
        GMapList.GetCoopMaps(CoopMaps);
        for (INT i = 0; i < CoopMaps.Num(); i++) {
            check(i < CoopMaps.Num());
            CMapInfo *Map = CoopMaps(i);
            if (Map)
                Maps.AddItem(Map->GetId());
        }
    } else {
        switch (Mode) {
        case 1: {
            CMapInfo *Map = GMapList.Find(Profile->CoopMaps(0).MapId);
            if (Map && Map->bCoop)
                Maps.AddItem(Map->GetId());
            break;
        }
        case 2:
        case 3: {
            for (INT i = 0; i < Profile->CoopMaps.Num(); i++) {
                CMapInfo *Map = GMapList.Find(Profile->CoopMaps(i).MapId);
                if (Map && Map->bCoop)
                    Maps.AddItem(Map->GetId());
            }
            TArray<CMapInfo *> AddedMaps;
            GMapList.GetAddedMaps(AddedMaps);
            for (INT j = 0; j < AddedMaps.Num(); j++) {
                CMapInfo *Map = AddedMaps(j);
                if (Map && Map->bCoop)
                    Maps.AddItem(Map->GetId());
            }
            break;
        }
        }
    }
}

// CSessionMapOption::Edit
void CSessionMapOption::Edit()
{
    TArray<FString> Names;
    for (INT i = 0; i < Maps.Num(); i++)
        new(Names) FString(GetMapTitle(Maps(i), bAll));
    if (List)
        List->OfferValues(Names, Index, this);
}

// CSessionDifficultyOption::Edit
void CSessionDifficultyOption::Edit()
{
    TArray<FString> Names;
    for (INT i = bAll ? 0 : 1; i < 4; i++)
        new(Names) FString(GetDifficultyName(i, bAll));
    if (List)
        List->OfferValues(Names, bAll ? Difficulty : Difficulty - 1, this);
}

// CSessionLanguageOption::Edit
void CSessionLanguageOption::Edit()
{
    TArray<FString> Names;
    for (INT i = bAll ? 0 : 1; i < 10; i++)
        new(Names) FString(GetLanguageName(i, bAll));
    if (List)
        List->OfferValues(Names, Language - (bAll ? 0 : 1), this);
}

// CSessionModeOption::Edit
void CSessionModeOption::Edit()
{
    UBOOL bLocked = 0;
    if (List && List->GetManager()->Profile) {
        CPlayerProfile *Profile = List->GetManager()->Profile;
        bLocked = Profile->CoopMaps(Profile->CoopMaps.Num() - 1).Completed == 0;
    }
    TArray<FString> Names;
    for (INT i = bAll ? 0 : 1; i < 4; i++) {
        if (i != 1 && (!bLocked || i != 3))
            new(Names) FString(GetModeName(i, bAll));
    }
    if (List)
        List->OfferValues(Names, bAll ? (Mode == 0 ? 0 : Mode - 1) : Mode - 2, this);
}

// CNumberOption::Edit
void CNumberOption::Edit()
{
    TArray<FString> Names;
    INT Selected = 0;
    for (INT i = bAll ? Min - 1 : Min; i <= Max; i += Step) {
        new(Names) FString(GetNumberName(i, bAll));
        if (Number == i)
            Selected = Names.Num() - 1;
    }
    if (List) {
        List->OfferValues(Names, Selected, this);
        if (List->GetManager()->GetAudio())
            List->GetManager()->GetAudio()->PlaySound(List->GetManager()->GetController()->Pawn,
                                                      List->GetManager()->GetInteraction()->m_sndOpenPopUp, 3, 0, 0, 0, 0);
    }
}

// CYesNoOption::Edit
void CYesNoOption::Edit()
{
    if (bAll) {
        TArray<FString> Names;
        new(Names) FString(Localize(L"OPTIONSVALUE", L"OptionAll", L"Localization\\PreGameMenus",
                                    0, 0, 1));
        new(Names) FString(Localize(L"OPTIONSVALUE", L"OptionNo", L"Localization\\PreGameMenus", 0,
                                    0, 1));
        new(Names) FString(Localize(L"OPTIONSVALUE", L"OptionYes", L"Localization\\PreGameMenus",
                                    0, 0, 1));
        if (List)
            List->OfferValues(Names, bAll ? Value + 1 : Value, this);
    } else {
        SelectNext();
        COption::OnValueChosen(0, 0, FString(L""));
    }
}

// CVoiceThroughSpeakersOption::Edit: guess: nothing in the program calls it
void CVoiceThroughSpeakersOption::Edit()
{
    if (List && List->GetManager() && List->GetManager()->GetEngine()
        && !List->GetManager()->GetEngine()->VirtualSlot69())
        return;
    CYesNoOption::Edit();
}
