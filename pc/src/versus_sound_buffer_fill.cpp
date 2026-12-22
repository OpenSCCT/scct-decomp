// versus_sound_buffer_fill.cpp -- copying samples into a DirectSound buffer
#include "versus_uniaudio_subsystem.h"

void appMemcpy(void *Dest, const void *Src, INT Count);
void ReportSoundError(HRESULT Result);                  // RVA 0x20d170, invented name

// FillSoundBuffer: writes the samples from this offset on; a ring buffer takes them in two parts.
bool FillSoundBuffer(IDirectSoundBuffer *Buffer, DWORD Offset, const BYTE *Data, DWORD Bytes)
{
    if (Bytes) {
        void *First = 0;
        void *Second = 0;
        DWORD FirstBytes = 0;
        DWORD SecondBytes = 0;
        HRESULT Result = Buffer->Lock(Offset, Bytes, &First, &FirstBytes, &Second, &SecondBytes,
                                      0);
        if (Result < 0) {
            ReportSoundError(Result);
            return false;
        }
        if (FirstBytes)
            appMemcpy(First, Data, FirstBytes);
        if (SecondBytes)
            appMemcpy(Second, Data + FirstBytes, SecondBytes);
        Result = Buffer->Unlock(First, FirstBytes, Second, SecondBytes);
        if (Result < 0) {
            ReportSoundError(Result);
            return false;
        }
    }
    return true;
}

// Scaffolding for the link, not part of the unit.
void Driver_Fill(IDirectSoundBuffer *A, IDirectSoundBuffer *B, DWORD Offset, const BYTE *Data,
                 DWORD Bytes)
{
    FillSoundBuffer(A, Offset, Data, Bytes);
    FillSoundBuffer(B, Offset + 1, Data, Bytes + 1);
}
