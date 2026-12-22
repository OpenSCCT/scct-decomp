// versus_input_bindings.h -- UInput and the commands its key bindings are compiled into
//
// Offsets and vtable slots come from the retail code at 0xfbf60-0xff140. The command classes have
// no names in retail; theirs are invented from the binding keyword each one is built for.
#ifndef VERSUS_INPUT_BINDINGS_H
#define VERSUS_INPUT_BINDINGS_H

#include "versus_core_function.h"

typedef float FLOAT;

enum EInputKey { IK_None = 0, IK_MAX = 255 };
enum EInputAction { IST_None = 0, IST_Press = 1, IST_Hold = 2, IST_Release = 3 };
enum { CPF_Input = 0x4 };

class UInput;

class AActor : public UObject {
public:
    INT unk_28[(0x2fc - 0x28) / 4];
    UObject *Pawn;              // 0x2fc; name invented, passed as a function's first argument
};

class UViewport : public UObject {
public:
    INT unk_28[2];
    AActor *Actor;              // 0x30
};

class UEnum : public UField {
public:
    TArray<FName> Names;        // 0x30
};

class UByteProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UFloatProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

extern FOutputDevice *GLog;
extern UBOOL GIsRunning;

// One step of a compiled binding.
class FInputCommand {
public:
    virtual ~FInputCommand() {}
    virtual void Execute(UInput *Input) = 0;
    virtual void SetAxisValue(FLOAT Value) {}
    virtual void Virtual3() = 0;

    // FAKEMATCH: the global operator new. The link expands its first four calls in the binding
    // parser and keeps the rest as calls; this copy stands for the ones it keeps.
    static void *operator new(unsigned int Size);
    static void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
};

// The commands of one binding or alias. AddItem is the engine array's own; the core header that
// this one builds on leaves it out.
// FAKEMATCH: one AddItem. The link expands the first four calls in the binding parser and keeps
// the rest as calls; AddItemExpanded is the same body for those four.
class FInputCommandArray : public TArray<FInputCommand *> {
public:
    __declspec(noinline) INT AddItem(FInputCommand *const &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    INT AddItemExpanded(FInputCommand *const &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Shrink()
    {
        if (ArrayMax != ArrayNum) {
            ArrayMax = ArrayNum;
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(FInputCommand *), L"FArray");
        }
    }
    void DeleteAll()
    {
        INT i = Num() - 1;
        if (i >= 0) {
            do {
                if ((*this)(i))
                    delete (*this)(i);
            } while (--i >= 0);
            Empty();
        }
    }
};

struct FInputAlias {
    FName Alias;
    FString Command;
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

// UInput's object base. The UObject of versus_core_class.h declares virtual functions that belong
// to its fields too, which would move UInput's own slots.
class USubsystem {
public:
    virtual ~USubsystem();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Destroy();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();

    INT unk_4[9];
};

class UInput : public USubsystem, public FExec {
public:
    virtual void Virtual22();
    virtual void Init(UViewport *InViewport);
    virtual UBOOL PreProcess(EInputKey Key, EInputAction State, FLOAT Delta);
    virtual UBOOL Process(FOutputDevice &Ar, EInputKey Key, EInputAction State, FLOAT Delta);
    virtual void DirectAxis(EInputKey Key, FLOAT Value, FLOAT DeltaSeconds);
    virtual void ReadInput(FLOAT DeltaSeconds, FOutputDevice &Ar);
    virtual void ResetInput();
    virtual const TCHAR *GetKeyName(EInputKey Key) const;
    virtual void GetLocalizedKeyName(EInputKey Key, FString &Result);
    virtual UBOOL FindKeyName(const TCHAR *KeyName, EInputKey &Key) const;
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void CompileKeyBindings();
    virtual void ClearBindings();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    UBOOL IsAxisLatched(INT Direction) const { return bAxisLatched[Direction]; }

    void BuildKeyMaps();
    void CompileAliases();
    void DeleteCompiledAliases();
    void DeleteCompiledBindings();
    void CompileBindings();
    void CompileCommand(const TCHAR *Text, FInputCommandArray *Commands, UBOOL bBinding);
    UBOOL ParseFunctionName(const TCHAR *&Text, FName &Name);
    UBOOL FindAliasIndex(FName Name, INT *Index);
    UBOOL FindAlias(const TCHAR *Text, INT *Index);

    FInputAlias Aliases[20];                        // 0x2c
    FString Bindings[255];                          // 0x16c
    UViewport *Viewport;                            // 0xd60
    UEnum *InputKeys;                               // 0xd64
    EInputAction InputAction;                       // 0xd68
    FLOAT InputDelta;                               // 0xd6c
    BYTE KeyDownTable[255];                         // 0xd70
    BYTE bAxisLatched[4];                           // 0xe6f
    FInputCommandArray CompiledBindings[255];       // 0xe74
    FInputCommandArray CompiledAliases[20];         // 0x1a68
    UBOOL bAliasesCompiled;                         // 0x1b58
};
typedef char UInputSizeCheck[sizeof(UInput) == 0x1b5c ? 1 : -1];

#endif
