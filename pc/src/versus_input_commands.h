// versus_input_commands.h -- the commands a key binding is compiled into, and how they are parsed
//
// Retail names none of these classes. Their names are invented from the keyword that builds each
// one, and so are the lookups' names.
#ifndef VERSUS_INPUT_COMMANDS_H
#define VERSUS_INPUT_COMMANDS_H

#include "versus_input_bindings.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }
inline void *appMalloc(DWORD Count, const TCHAR *Tag) { return GMalloc->Malloc(Count, Tag); }
inline void *operator new(unsigned int Size) { return appMalloc(Size, L"new"); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
inline INT appStrlen(const TCHAR *Text) { return static_cast<INT>(wcslen(Text)); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

UBOOL ParseLine(const TCHAR **Stream, TCHAR *Result, INT MaxLen, UBOOL Exact);
UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);
INT ExtractNumberMarker_11960(TCHAR *Text);

// "BUTTON" and "INVBUTTON": a byte property that follows the key.
class FButtonCommand : public FInputCommand {
public:
    FButtonCommand(INT InOffset, UBOOL bInInvert) : Offset(InOffset), bInvert(bInInvert) {}
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    INT Offset;
    UBOOL bInvert;
};

// "PULSE": a byte property set for one frame.
class FPulseCommand : public FInputCommand {
public:
    FPulseCommand(INT InOffset) : Offset(InOffset) {}
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    INT Offset;
};

// "TOGGLE" and "INVTOGGLE": a byte property that a press turns over.
class FToggleCommand : public FInputCommand {
public:
    FToggleCommand(INT InOffset, UBOOL bInInvert) : Offset(InOffset), bInvert(bInInvert) {}
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    INT Offset;
    UBOOL bInvert;
};

// "COUNT": a byte property that counts the presses.
class FCountCommand : public FInputCommand {
public:
    FCountCommand(INT InOffset) : Offset(InOffset) {}
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    INT Offset;
};

// "AXIS": a float property that follows an axis.
class FAxisCommand : public FInputCommand {
public:
    FAxisCommand(INT InOffset, FLOAT InSpeed, FLOAT InSpeedBase, FLOAT InDeadZone, INT InInvert);
    virtual void Execute(UInput *Input);
    virtual void SetAxisValue(FLOAT Value);
    virtual void Virtual3();

    INT Offset;
    FLOAT Speed;
    FLOAT SpeedBase;
    FLOAT DeadZone;
    INT Invert;
};

// "HAXISBUTTONS" and "VAXISBUTTONS": an axis that presses the joystick's direction keys.
class FAxisButtonsCommand : public FInputCommand {
public:
    FAxisButtonsCommand(UBOOL bInHorizontal, FLOAT InSpeed, FLOAT InDeadZone, FLOAT InSpeedBase,
        FLOAT InLimit);
    virtual void Execute(UInput *Input);
    virtual void SetAxisValue(FLOAT Value);
    virtual void Virtual3();

    UBOOL bHorizontal;
    FLOAT Speed;
    FLOAT DeadZone;
    FLOAT SpeedBase;
    FLOAT Limit;
};

// "OnRelease": a line to run when the key goes up.
class FReleaseCommand : public FInputCommand {
public:
    FReleaseCommand(const TCHAR *InText);
    virtual ~FReleaseCommand();
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    FString Text;
};

// "Alias": the commands of one of the aliases.
class FAliasCommand : public FInputCommand {
public:
    FAliasCommand(INT InIndex) : Index(InIndex) {}
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    INT Index;
};

// "Function": a script function's name and the text of its arguments.
class FFunctionCommand : public FInputCommand {
public:
    FFunctionCommand(const FName &InFunctionName, const TCHAR *InArguments);
    virtual ~FFunctionCommand();
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    FName FunctionName;
    FString Arguments;
};

// "Console": a line for the console.
class FConsoleCommand : public FInputCommand {
public:
    FConsoleCommand(const TCHAR *InText);
    virtual ~FConsoleCommand();
    virtual void Execute(UInput *Input);
    virtual void Virtual3();

    FString Text;
};

inline DWORD GetTypeHash(const FName &Name) { return Name.Index; }

// A hash table from names to property offsets.
class FKeyMapBase {
public:
    struct TPair {
        TPair(const FName &InKey, const INT &InValue) : Key(InKey), Value(InValue) {}

        INT HashNext;
        FName Key;
        INT Value;
    };

    // The pairs own their memory, as an engine array does.
    class TPairArray : public TArray<TPair> {
    public:
        TPairArray() { Data = 0; ArrayNum = 0; ArrayMax = 0; }
        ~TPairArray() { FArray::Remove(0, ArrayNum, sizeof(TPair)); }
    };

    FKeyMapBase();
    INT &Set(const FName &Key, const INT &Value);
    INT FindRef(const FName &Key);
    INT &Add(const FName &Key, const INT &Value);
    void Rehash();

    TPairArray Pairs;
    INT *Hash;
    INT HashCount;
};
class FKeyMap : public FKeyMapBase {
};
extern FKeyMap *GButtonOffsets;
extern FKeyMap *GAxisOffsets;

INT FindButtonOffset(FName Name);
INT FindAxisOffset(FName Name);

#endif
