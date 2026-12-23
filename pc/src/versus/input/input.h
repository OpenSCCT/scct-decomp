// input/input.h -- UInput, which turns keys into the commands that are bound to them
//
// Offsets and vtable slots come from the retail code of the class, the names of the functions from
// the error texts of the shipped editor. Members without a registered property have invented
// names: only Aliases and Bindings are registered.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// SetAxisValue, CountBytes, PreProcess, StaticConfigName, IsAxisLatched, KeyDown,
// SetInputAction, SetInputDelta, ParseFunctionName, FindAliasIndex, FindAlias.
#ifndef VERSUS_INPUT_INPUT_H
#define VERSUS_INPUT_INPUT_H

#include "../core/containers.h"
#include "../core/exec.h"
#include "../core/output_device.h"
#include "../object/subsystem.h"
#include "input_keys.h"
#include "input_alias.h"

class UEnum;
class UInput;
class UViewport;

// One step of a compiled binding. The name is invented, as are those of its functions.
class FInputCommand {
public:
    virtual ~FInputCommand() {}
    virtual void Execute(UInput *Input) = 0;
    virtual void SetAxisValue(FLOAT Value) {}
    virtual void CountBytes(FArchive &Ar) = 0;
};

// Engine.Input: 0x1b5c bytes
class UInput : public USubsystem, public FExec {
public:
    UInput();
    virtual ~UInput();
    static void InternalConstructor(void *Mem);
    static void StaticInitInput();

    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    virtual void Init(UViewport *InViewport);                               // slot 23
    virtual UBOOL PreProcess(EInputKey Key, EInputAction State, FLOAT Delta);
    virtual UBOOL Process(FOutputDevice &Ar, EInputKey Key, EInputAction State, FLOAT Delta);
    virtual void DirectAxis(EInputKey Key, FLOAT Value, FLOAT DeltaSeconds);
    virtual void ReadInput(FLOAT DeltaSeconds, FOutputDevice &Ar);
    virtual void ResetInput();                                              // slot 28
    virtual const TCHAR *GetKeyName(EInputKey Key) const;
    virtual void GetLocalizedKeyName(EInputKey Key, FString &Result);
    virtual UBOOL FindKeyName(const TCHAR *KeyName, EInputKey &Key) const;
    virtual void OptimizeInputBindings();                                   // slot 32
    virtual void RefreshAliasesAndBindingsFromDefaultObject();
    virtual void RefreshBindings();
    virtual void FreeBindings();                                            // slot 35

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static FName StaticConfigName() { return NAME_PC_input; }

    UBOOL IsAxisLatched(INT Direction) const { return bAxisLatched[Direction]; }
    BYTE &KeyDown(INT Key)
    {
        return KeyDownTable[Key < 0 ? 0 : Key < 254 ? Key : 254];
    }
    void SetInputAction(EInputAction Action) { InputAction = Action; }
    void SetInputDelta(FLOAT Delta) { InputDelta = Delta; }

    void GetButtonAndAxisOffsets();
    void OptimizeAliases();
    void OptimizeBindings();
    void FreeOptimizedAliasCommands();
    void FreeOptimizedBindingCommands();
    void CompileCommand(const TCHAR *Text, TArray<FInputCommand *> *Commands, UBOOL bBinding);
    UBOOL ParseFunctionName(const TCHAR *&Text, FName &Name);
    UBOOL FindAliasIndex(FName Name, INT *Index);
    UBOOL FindAlias(const TCHAR *Text, INT *Index);

    FInputAlias Aliases[20];
    FStringNoInit Bindings[255];                    // the text bound to each key
    UViewport *Viewport;                            // +0xd60
    UEnum *InputKeys;                               // EInputKey, for the names of the keys
    EInputAction InputAction;                       // what Process is running for
    FLOAT InputDelta;
    BYTE KeyDownTable[255];                         // +0xd70
    BYTE bAxisLatched[4];                           // +0xe6f
    TArray<FInputCommand *> CompiledBindings[255];  // +0xe74
    TArray<FInputCommand *> CompiledAliases[20];    // +0x1a68
    UBOOL bAliasesCompiled;
};

#endif // VERSUS_INPUT_INPUT_H
