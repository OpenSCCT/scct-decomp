// dare_audio_update_thread.cpp -- UDareAudioSubsystem: the thread that keeps sounds going while the game loads
#include "../core/compiled_out_check.h"
#include "../lib/dare/propagation_manager.h"
#include "dare_audio_subsystem.h"

// UpdateSounds: what the thread does until the game tells it to stop. The name is invented.
unsigned long __stdcall UpdateSounds(void *Parameter)
{
    UDareAudioSubsystem *Audio = (UDareAudioSubsystem *)Parameter;
    while (Audio->bUpdateThreadRuns)
        SynchronizeSound();
    CloseHandle(Audio->UpdateThread);
    Audio->UpdateThread = 0;
    return 0;
}

// UDareAudioSubsystem::StartUpdateThread: slot 98, the name is invented
void UDareAudioSubsystem::StartUpdateThread()
{
    bUpdateThreadRuns = 1;
    UpdateThread = CreateThread(0, 0x400, UpdateSounds, this, 0, 0);
}
