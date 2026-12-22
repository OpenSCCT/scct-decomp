// versus_input_command_archive.cpp -- how a key binding's commands count their memory, and the axis
// command's speed
//
// The classes are those of versus_input_commands.h, whose names are invented. That header declares
// slot 3 without its archive parameter, so the commands are declared again here. CountBytes is named
// after the archive call it makes.
#include "versus_texture_layout.h"

class UInput;

class FString : public TArray<TCHAR> {
};

class FInputCommand {
public:
    virtual ~FInputCommand();
    virtual void Execute(UInput *Input) = 0;
    virtual void SetAxisValue(FLOAT Value) {}
    virtual void CountBytes(FArchive &Ar) = 0;
};

// "BUTTON" (vtable 0x10c03eb4) and "TOGGLE", which has the same members.
class FButtonCommand : public FInputCommand {
public:
    virtual void CountBytes(FArchive &Ar);

    INT Offset;
    UBOOL bInvert;
};

// "PULSE" (vtable 0x10c03e94); "COUNT" and "Alias" are as large.
class FPulseCommand : public FInputCommand {
public:
    virtual void CountBytes(FArchive &Ar);

    INT Offset;
};

// "AXIS" (vtable 0x10c03ef4). The axis buttons command is as large and has its speed at the same
// place.
class FAxisCommand : public FInputCommand {
public:
    virtual void SetAxisValue(FLOAT Value);
    virtual void CountBytes(FArchive &Ar);

    INT Offset;
    FLOAT Speed;                        // +0x08
    FLOAT SpeedBase;
    FLOAT DeadZone;
    INT Invert;
};

// "Function" (vtable 0x10c03ea4).
class FFunctionCommand : public FInputCommand {
public:
    virtual void CountBytes(FArchive &Ar);

    FName FunctionName;
    FString Arguments;
};

// FButtonCommand::CountBytes
void FButtonCommand::CountBytes(FArchive &Ar)
{
    Ar.CountBytes(sizeof(*this), sizeof(*this));
}

// FPulseCommand::CountBytes
void FPulseCommand::CountBytes(FArchive &Ar)
{
    Ar.CountBytes(sizeof(*this), sizeof(*this));
}

// FAxisCommand::SetAxisValue
void FAxisCommand::SetAxisValue(FLOAT Value)
{
    Speed = Value;
}

// FAxisCommand::CountBytes
void FAxisCommand::CountBytes(FArchive &Ar)
{
    Ar.CountBytes(sizeof(*this), sizeof(*this));
}

// FFunctionCommand::CountBytes: the text of the arguments is left out.
void FFunctionCommand::CountBytes(FArchive &Ar)
{
    Ar.CountBytes(sizeof(*this), sizeof(*this));
}
