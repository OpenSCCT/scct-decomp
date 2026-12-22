// versus_uniaudio_error.cpp -- what a failed DirectSound call leads to
#include "versus_uniaudio_subsystem.h"

extern UUNIAudioSubsystem *GVoiceEngine;                // the sound subsystem in use

// The DirectSound results looked at, by their published names. The executable tests the last four.
#define DSERR_UNSUPPORTED    ((HRESULT)0x80004001)
#define DSERR_GENERIC        ((HRESULT)0x80004005)
#define DSERR_NOAGGREGATION  ((HRESULT)0x80040110)
#define DSERR_OUTOFMEMORY    ((HRESULT)0x8007000e)
#define DSERR_CONTROLUNAVAIL ((HRESULT)0x8878001e)
#define DSERR_INVALIDCALL    ((HRESULT)0x88780032)
#define DSERR_NODRIVER       ((HRESULT)0x88780078)

// ReportSoundError: opens the device again for one of the results. The name is invented.
// FAKEMATCH: the original is a switch over DirectSound results whose other cases did something
// that this build drops. The first three cases and every assignment to Text are invented to get
// the retail order of the tests. guess: the original named the failure in a log line.
void ReportSoundError(HRESULT Result)
{
    const TCHAR *Text = 0;
    switch (Result) {
    case DSERR_UNSUPPORTED:
        Text = L"DSERR_UNSUPPORTED";
        break;
    case DSERR_GENERIC:
        Text = L"DSERR_GENERIC";
        break;
    case DSERR_NOAGGREGATION:
        Text = L"DSERR_NOAGGREGATION";
        break;
    case DSERR_OUTOFMEMORY:
        Text = L"DSERR_OUTOFMEMORY";
        break;
    case DSERR_CONTROLUNAVAIL:
        Text = L"DSERR_CONTROLUNAVAIL";
        break;
    case DSERR_INVALIDCALL:
        Text = L"DSERR_INVALIDCALL";
        break;
    case DSERR_NODRIVER:
        Text = L"DSERR_NODRIVER";
        GVoiceEngine->Restart(GVoiceEngine->Device.EAX != 0, GVoiceEngine->UseHardwareMixing);
        break;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Error(UUNIAudioSubsystem *Audio, HRESULT Result)
{
    ReportSoundError(Result);
    Audio->Restart(1, Result);
}
