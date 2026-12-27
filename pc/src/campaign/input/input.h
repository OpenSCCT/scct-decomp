// input.h -- UInput, what turns the keys and axes of a viewport into script variables and commands
//
// The scripts declare nothing of the class. The sizes and slots come from its registration and its vtable, the names of
// the functions that Versus has as well are those of Versus, all others and those of the members are invented.
#ifndef CAMPAIGN_INPUT_INPUT_H
#define CAMPAIGN_INPUT_INPUT_H

#include "../core/containers.h"
#include "../core/mem_cache.h"
#include "../engine/input_key.h"
#include "../engine/input_key.h"
#include "../object/object_enums.h"
#include "../object/subsystem.h"

class AActor;
class FArchive;
class UEngine;
class UEnum;
class UProperty;
class UStruct;
class UViewport;

enum { INPUT_KEY_COUNT = 255 };

// The state of a key in UInput::KeyState
enum EInputKeyState {
    KEYSTATE_Down      = 0x01,
    KEYSTATE_Disabled  = 0x02,
    KEYSTATE_Enabled   = 0x04,
    KEYSTATE_Repeats   = 0x08,
    KEYSTATE_HostOnly  = 0x10,
    KEYSTATE_SentUp    = 0x20,      // pressed as a local key, released through the co-op input
    KEYSTATE_Timed     = 0x40,      // sent with how far or how long
    KEYSTATE_SentDown  = 0x80
};

// Stand in for a key in a recording
enum {
    RECORD_FrameStart = 0x88,
    RECORD_FrameEnd   = 0x89,
    RECORD_End        = 0x8a
};

// The input variables of a class, in the cache of the engine. The name is invented.
struct FInputProperties {
    INT        Count;
    UProperty *Properties[1];
};

// A named command of the input system.
struct FInputAlias {
    FName         Alias;
    FStringNoInit Command;
};

namespace Quazal {
class PlayerInput;
}

// The time of the frame that is recorded or played. The name is invented.
extern DWORD GRecordedTicks;                // 0x111f9f40

#pragma pack(push, 4)

// Engine.Input: 0x107c bytes, 58 virtual functions
class UInput : public USubsystem {
public:
    UInput();
    virtual ~UInput() { ConditionalDestroy(); }

    virtual void Serialize(FArchive &Ar);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    virtual void Init(UViewport *InViewport, Quazal::PlayerInput *InCoopInput);                     // slot 25
    virtual UBOOL IsUsableKey(INT Key);                                                         // slot 26
    virtual UBOOL PreProcess(INT Key, INT Action, FLOAT Delta);                                 // slot 27
    virtual UBOOL Process(FOutputDevice &Ar, INT Key, INT Action, UBOOL bSent, FLOAT Delta);    // slot 28
    virtual void DirectAxis(INT Key, FLOAT Value, FLOAT DeltaSeconds);                          // slot 29
    virtual void ReadInput(FLOAT DeltaSeconds, FOutputDevice &Ar);                              // slot 30
    virtual void ResetInput(DWORD Flags);                                                       // slot 31
    virtual const TCHAR *GetKeyName(INT Key);                                                   // slot 32
    virtual UBOOL FindKeyName(const TCHAR *KeyName, INT &Key);                                  // slot 33
    virtual Quazal::PlayerInput *GetCoopInput();                                                    // slot 34
    virtual void SetCoopInput(Quazal::PlayerInput *InCoopInput);                                    // slot 35
    virtual UBOOL ReadCoopInput();                                                              // slot 36
    virtual void SetAngles(const INT *Angles);                                                  // slot 37
    virtual void GetAngles(FLOAT *Angles);                                                      // slot 38
    virtual INT GetCoopState();                                                                 // slot 39
    virtual void OpenRecording(UEngine *InEngine);                                              // slot 40
    virtual void CloseRecording();                                                              // slot 41
    // Writes a key or an axis into the recording. RecordKey returns whether the key is to be ignored, RecordAxis
    // whether the axis is.
    virtual UBOOL RecordKey(INT Key, INT Action, FLOAT Delta);                                  // slot 42
    virtual UBOOL RecordAxis(BYTE Key, FLOAT Value, FLOAT Delta);                               // slot 43
    virtual UBOOL PlayRecordedStart(UBOOL bStarted);                                            // slot 44
    virtual UBOOL PlayRecordedStep();                                                           // slot 45
    virtual void EndFrame(INT Unused);                                                          // slot 46
    virtual UBOOL HasRecording();                                                               // slot 47
    virtual void SerializeRecorded(FLOAT *Value);                                               // slot 48
    virtual void DisableInput();                                                                // slot 49
    virtual void EnableInput();                                                                 // slot 50
    virtual void DisablePadKeys(DWORD KeptKeys);                                                // slot 51
    virtual void EnablePadKeys();                                                               // slot 52
    virtual void DisableTextKeys();                                                             // slot 53
    virtual void EnableTextKeys();                                                              // slot 54
    virtual BYTE *FindButtonName(AActor *Actor, const TCHAR *ButtonName);                       // slot 55
    virtual FLOAT *FindAxisName(AActor *Actor, const TCHAR *AxisName);                          // slot 56
    virtual void ExecInputCommands(const TCHAR *Cmd, FOutputDevice &Ar);                        // slot 57

    static UBOOL IsPadKey(INT Key);                                             // 0x1349a0
    void PollPadKey(INT Key);                                                   // 0x135160
    static FInputProperties *GetInputProperties(UStruct *Class, FMemCache::FCacheItem *&Item);   // 0x1372c0
    UBOOL IsPlayingRecording();                                                 // 0x135580
    bool IsMeasuring();                                                         // 0x1355b0, whether a demo is played
    void GetBindingsOf(const TCHAR *Command, TArray<EInputKey> &Keys);                // 0x1389f0
    BYTE FindBinding(const TCHAR *Command, INT Skip);                           // 0x136840
    void RebindKey(const TCHAR *KeyName, const TCHAR *Command, const TCHAR *OldKeyName);  // 0x1368a0
    void MoveBinding(INT Key, const TCHAR *Command, INT OldKey);                // 0x136930

    FInputAlias            Aliases[40];                 // 0x2c
    FStringNoInit          Bindings[INPUT_KEY_COUNT];   // 0x2ac, the command of each key
    UViewport             *Viewport;                    // 0xea0
    INT                    RepeatedKey;                 // 0xea4
    DOUBLE                 NextRepeatTime;              // 0xea8
    FLOAT                  FirstRepeatDelay;            // 0xeb0, these five come from the configuration file
    FLOAT                  RepeatDelay;                 // 0xeb4
    FLOAT                  AnalogThreshold;             // 0xeb8
    UBOOL                  UseAnalogAsPad;              // 0xebc
    UBOOL                  XBoxControllerAxis;          // 0xec0
    FLOAT                  unk_ec4;
    UBOOL                  bSendsInput;                 // 0xec8, the keys go through the co-op input
    UBOOL                  bPadDisabled;                // 0xecc
    BYTE                   unk_ed0[0x8];
    Quazal::PlayerInput    *CoopInput;                   // 0xed8
    INT                    StepsWithoutMenu;            // 0xedc, a guess
    FArchive              *RecordWriter;                // 0xee0
    FArchive              *RecordReader;                // 0xee4
    UBOOL                  bPlayingRecorded;            // 0xee8, while a recorded event is executed
    UEngine               *Engine;                      // 0xeec
    DOUBLE                 LastFrameTimes[10];          // 0xef0
    INT                    LastFrameIndex;              // 0xf40
    DOUBLE                 ShortestFrameTime;           // 0xf44, these are the results of a recorded demo
    DOUBLE                 LongestFrameTime;            // 0xf4c
    DOUBLE                 TotalFrameTime;              // 0xf54
    INT                    FrameCount;                  // 0xf5c
    UBOOL                  bWriteFrameGraph;            // 0xf60
    TArray<DOUBLE>         FrameTimes;                  // 0xf64
    UEnum                 *InputKeys;                   // 0xf70, EInputKey for the names of the keys
    INT                    InputAction;                 // 0xf74, what Process is running for
    FLOAT                  InputDelta;                  // 0xf78
    BYTE                   KeyState[INPUT_KEY_COUNT + 1];   // 0xf7c, the bits of EInputKeyState
};

#pragma pack(pop)

#endif // CAMPAIGN_INPUT_INPUT_H
