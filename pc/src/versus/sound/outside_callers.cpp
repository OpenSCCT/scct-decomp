// outside_callers.cpp --

#include "uniaudio_frame_scene.h"

// Never a unit of its own. It keeps the ordinary calling convention of ReportSoundError.

void ReportSoundError(HRESULT Result);

void Driver_ErrorUsers(HRESULT Result)
{
    ReportSoundError(Result);
}

// Never a unit. Compiled without /GL. Retail's other objects call this destructor as well, which
// leaves the object in ecx, where the exception clean-up of UUNIAudioSubsystem::Update passes it.

// Scaffolding for the link, not part of any unit.
void ReleaseSimpleArray(FSArray *Array)
{
    Array->~FSArray();
}
