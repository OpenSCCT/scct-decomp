// dare_audio_construction.cpp -- UDareAudioSubsystem: how it starts and ends
#include "dare_audio_subsystem.h"

// UDareAudioSubsystem::UDareAudioSubsystem
UDareAudioSubsystem::UDareAudioSubsystem()
{
    GSoundStarted = 0;
    unk_e4 = 0;
    bFadingOut = 0;
    unk_e8 = 0;
    bPaused = 0;
    unk_fc = 0;
    CountedSounds = 0;
    unk_128 = 0;
    UpdateThread = 0;
    Player = 0;
    bUpdateThreadRuns = 0;
    unk_100 = 0;
    bOriginalVoices = 0;
    unk_12c = 0;
/*@    SetFlags(0x8000000);
    unk_1a0 = -1;
    unk_1a4 = -1;
|||    ObjectFlags = ObjectFlags | 0x8000000;
    unk_1a0 = -1;
    unk_1a4 = -1;
|||    unk_1a0 = -1;
    unk_1a4 = -1;
    SetFlags(0x8000000);
|||    unk_1a0 = unk_1a4 = -1;
    SetFlags(0x8000000);
|||    SetFlags(GetFlags() | 0x8000000);
    unk_1a0 = -1;
    unk_1a4 = -1;
@*/}

// UDareAudioSubsystem::Destroy: gives back what the library holds
void UDareAudioSubsystem::Destroy()
{
    UObject::Destroy();
    if (GSoundStarted) {
        StopAllSounds();
        for (INT i = 0; i < Openings.Num(); i++)
            DPSP_DeleteOpening(Openings(i).Opening);
        for (INT j = 0; j < Zones.Num(); j++)
            DPSP_DeleteZone(Zones(j).Zone);
        DPVS_Exit();
        DPSP_Exit();
        DeleteMicrophones();
        CloseProject();
        ShutDownSound();
        EndVolumetricSounds();
    }
    GDareAudio = 0;
    GSoundStarted = 0;
}
