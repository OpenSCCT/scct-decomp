// input_command_archive.cpp -- how a key binding's commands count their memory, and the axis
// command's speed
//
// CountBytes is named after the archive call it makes.
#include "../materials/texture_layout.h"
#include "../core/containers.h"
#include "input_command_types.h"

class UInput;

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
