// input/input_command_types.h -- the commands that a key binding is compiled into
//
// Retail names none of these classes. Their names are invented from the keyword that builds each
// one.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// CountBytes, SetAxisValue.
#ifndef VERSUS_INPUT_INPUT_COMMAND_TYPES_H
#define VERSUS_INPUT_INPUT_COMMAND_TYPES_H

#include "input.h"

// "BUTTON" and "INVBUTTON": a byte property that follows the key.
class FButtonCommand : public FInputCommand {
public:
    FButtonCommand(INT InOffset, UBOOL bInInvert) : Offset(InOffset), bInvert(bInInvert) {}
    virtual void Execute(UInput *Input);
    virtual void CountBytes(FArchive &Ar);

    INT Offset;
    UBOOL bInvert;
};

// "PULSE": a byte property set for one frame.
class FPulseCommand : public FInputCommand {
public:
    FPulseCommand(INT InOffset) : Offset(InOffset) {}
    virtual void Execute(UInput *Input);
    virtual void CountBytes(FArchive &Ar);

    INT Offset;
};

// "TOGGLE" and "INVTOGGLE": a byte property that a press turns over.
class FToggleCommand : public FInputCommand {
public:
    FToggleCommand(INT InOffset, UBOOL bInInvert) : Offset(InOffset), bInvert(bInInvert) {}
    virtual void Execute(UInput *Input);
    virtual void CountBytes(FArchive &Ar);

    INT Offset;
    UBOOL bInvert;
};

// "COUNT": a byte property that counts the presses.
class FCountCommand : public FInputCommand {
public:
    FCountCommand(INT InOffset) : Offset(InOffset) {}
    virtual void Execute(UInput *Input);
    virtual void CountBytes(FArchive &Ar);

    INT Offset;
};

// "AXIS": a float property that follows an axis.
class FAxisCommand : public FInputCommand {
public:
    FAxisCommand(INT InOffset, FLOAT InSpeed, FLOAT InSpeedBase, FLOAT InDeadZone, INT InInvert);
    virtual void Execute(UInput *Input);
    virtual void SetAxisValue(FLOAT Value);
    virtual void CountBytes(FArchive &Ar);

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
    virtual void CountBytes(FArchive &Ar);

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
    virtual void CountBytes(FArchive &Ar);

    FString Text;
};

// "Alias": the commands of one of the aliases.
class FAliasCommand : public FInputCommand {
public:
    FAliasCommand(INT InIndex) : Index(InIndex) {}
    virtual void Execute(UInput *Input);
    virtual void CountBytes(FArchive &Ar);

    INT Index;
};

// "Function": a script function's name and the text of its arguments.
class FFunctionCommand : public FInputCommand {
public:
    FFunctionCommand(const FName &InFunctionName, const TCHAR *InArguments);
    virtual ~FFunctionCommand();
    virtual void Execute(UInput *Input);
    virtual void CountBytes(FArchive &Ar);

    FName FunctionName;
    FString Arguments;
};

// "Console": a line for the console.
class FConsoleCommand : public FInputCommand {
public:
    FConsoleCommand(const TCHAR *InText);
    virtual ~FConsoleCommand();
    virtual void Execute(UInput *Input);
    virtual void CountBytes(FArchive &Ar);

    FString Text;
};

#endif // VERSUS_INPUT_INPUT_COMMAND_TYPES_H
