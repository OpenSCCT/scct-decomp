// option_values.h -- the options of the menus and the values that they can take
//
// The names are invented, apart from the keys of the titles. The texts come from PreGameMenus.
#ifndef CAMPAIGN_MENUS_OPTION_VALUES_H
#define CAMPAIGN_MENUS_OPTION_VALUES_H

#include "map_list.h"
#include "option_list.h"
#include "player_profile.h"

// What the player asks for when a session is created or searched.
struct FSessionOptions {
    INT unk_0;
    TCHAR Name[20];                                 // 0x04
    TCHAR Password[16];                             // 0x2c
    INT bPrivate;                                   // 0x4c
    INT MapId;                                      // 0x50
    INT Difficulty;                                 // 0x54
    INT Mode;                                       // 0x58
    INT Language;                                   // 0x5c
    INT Voice;                                      // 0x60
    INT FriendlyFire;                               // 0x64
};

// The same of a session that was found.
struct FSessionSettings {
    BYTE unk_0[0x400];
    TCHAR Name[20];                                 // 0x400
    TCHAR Password[16];                             // 0x428
    BYTE unk_448[0x458 - 0x448];
    INT bPrivate;                                   // 0x458
    INT MapId;                                      // 0x45c
    INT Difficulty;                                 // 0x460
    INT unk_464;
    INT Mode;                                       // 0x468
    INT Language;                                   // 0x46c
    INT Voice;                                      // 0x470
    INT FriendlyFire;                               // 0x474
};

FString GetLanguageName(INT Language, UBOOL bAll);  // 0x273980
FString GetModeName(INT Mode, UBOOL bAll);          // 0x273ac0
FString GetNumberName(INT Number, UBOOL bAll);      // 0x273b70
FString GetYesNoName(UBOOL bYes);                   // 0x2738a0
FString GetYesNoAllName(UBOOL bYes, UBOOL bAll);    // 0x273bf0

// Vtable at VA 0x110e6f2c.
class COption : public COptionListener {
public:
    COption(UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void OnValueCanceled(INT Option2, INT Option3, INT Option4);
    virtual ~COption();
    virtual void SelectNext() = 0;
    virtual void SelectPrevious() = 0;
    virtual void Edit() = 0;
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual void FromProfile(CPlayerProfile *Profile) = 0;
    virtual void ToProfile(CPlayerProfile *Profile) = 0;
    virtual bool Store(FSessionOptions *Options);
    virtual FString GetTitle() = 0;
    virtual FString GetValue() = 0;

    void SetList(COptionList *InList) { List = InList; }

protected:
    UBOOL bAll;                                     // 0x04, the value that stands for all others comes first
    COptionList *List;                              // 0x08
};

// Vtable at VA 0x110e6f84.
class CSessionNameOption : public COption {
public:
    CSessionNameOption(UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void OnValueCanceled(INT Option2, INT Option3, INT Option4);
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
    void SetName(const TCHAR *InName);

private:
    TCHAR Name[20];                                 // 0x0c
};

// Vtable at VA 0x110e7188.
class CSessionMapOption : public COption {
public:
    CSessionMapOption(UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
    INT GetIndex();
    void SetMode(INT InMode);

private:
    TArray<INT> Maps;                               // 0x0c, their numbers
    INT Index;                                      // 0x18
    INT Mode;                                       // 0x1c
};

// Vtable at VA 0x110e6fbc.
class CSessionDifficultyOption : public COption {
public:
    CSessionDifficultyOption(UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();

private:
    INT Difficulty;                                 // 0x0c
};

// Vtable at VA 0x110e6ff4.
class CSessionPrivateOption : public COption {
public:
    CSessionPrivateOption();
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();

private:
    bool bPrivate;                                  // 0x0c
};

// Vtable at VA 0x110e702c.
class CSessionLanguageOption : public COption {
public:
    CSessionLanguageOption(UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();

private:
    INT Language;                                   // 0x0c
};

// Vtable at VA 0x110e7064.
class CSessionModeOption : public COption {
public:
    CSessionModeOption(UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();

private:
    // The mode decides which maps can be chosen.
    void UpdateMaps()
    {
        if (MapOption)
            MapOption->SetMode(Mode);
    }

    INT Mode;                                       // 0x0c
    CSessionMapOption *MapOption;                   // 0x10
};

// Vtable at VA 0x110e709c.
class CNumberOption : public COption {
public:
    CNumberOption(INT InMin, INT InMax, INT InStep, UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void OnValueCanceled(INT Option2, INT Option3, INT Option4);

protected:
    INT Min;                                        // 0x0c
    INT Max;                                        // 0x10
    INT Step;                                       // 0x14
    INT Number;                                     // 0x18
};

// Vtable at VA 0x110e70d4.
class CYesNoOption : public COption {
public:
    CYesNoOption(UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void OnValueCanceled(INT Option2, INT Option3, INT Option4);

protected:
    INT Value;                                      // 0x0c, -1 stands for both
};

class CSessionVoiceOption : public CYesNoOption {
public:
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CSessionFriendlyFireOption : public CYesNoOption {
public:
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CControllerVibrationOption : public CYesNoOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CControllerInvertLookOption : public CYesNoOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();

private:
    UBOOL bVertical;                                // 0x10
};

class CControllerAimingSensitivityOption : public CNumberOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CBrightnessOption : public CNumberOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CContrastOption : public CNumberOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CVoiceThroughSpeakersOption : public CYesNoOption {
public:
    virtual void Edit();
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CVoiceMaskingOption : public CYesNoOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CAppearOfflineOption : public CYesNoOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CQuickMatchVoiceOption : public CYesNoOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CQuickMatchModeOption : public CSessionModeOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CVoiceDetectionOption : public CYesNoOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CVolumeOption : public CNumberOption {
public:
    enum EVolume { VOLUME_MUSIC = 1, VOLUME_AMBIENT, VOLUME_SOUND_EFFECTS, VOLUME_VOICE };

    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();

private:
    INT Volume;                                     // 0x1c, one of EVolume
};

class CShowCommunicationsOption : public CYesNoOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

class CVoiceSensitivityOption : public CNumberOption {
public:
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
};

// Vtable at VA 0x110e710c.
class CSessionPasswordOption : public COption {
public:
    // InAll is not used.
    CSessionPasswordOption(UBOOL bInAll);
    virtual void OnValueChosen(INT Index, INT Option, const FString &Text);
    virtual void SelectNext();
    virtual void SelectPrevious();
    virtual void Edit();
    virtual FString GetValue();
    virtual void OnValueCanceled(INT Option2, INT Option3, INT Option4);
    virtual void LoadOptions(const FSessionOptions *Options);
    virtual void LoadSettings(const FSessionSettings *Settings);
    virtual bool Store(FSessionOptions *Options);
    virtual void FromProfile(CPlayerProfile *Profile);
    virtual void ToProfile(CPlayerProfile *Profile);
    virtual FString GetTitle();
    void SetPassword(const TCHAR *Text);

private:
    TCHAR Password[16];                             // 0x0c, in capitals
};

#endif // CAMPAIGN_MENUS_OPTION_VALUES_H
