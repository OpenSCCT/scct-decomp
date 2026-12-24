// direct_sound_error.h -- reports a failed DirectSound call of the sound library
#ifndef CAMPAIGN_LIB_DARE_DIRECT_SOUND_ERROR_H
#define CAMPAIGN_LIB_DARE_DIRECT_SOUND_ERROR_H

#include <stdio.h>
#include <string.h>

#include "sound_library.h"

// The result codes of DirectSound this function has a text for. The names are those of the public interface.
#define DS_OK 0
#define DS_NO_VIRTUALIZATION 0x0878000a
#define DSERR_UNSUPPORTED 0x80004001
#define DSERR_NOINTERFACE 0x80004002
#define DSERR_GENERIC 0x80004005
#define DSERR_NOAGGREGATION 0x80040110
#define DSERR_OUTOFMEMORY 0x8007000e
#define DSERR_INVALIDPARAM 0x80070057
#define DSERR_ALLOCATED 0x8878000a
#define DSERR_CONTROLUNAVAIL 0x8878001e
#define DSERR_INVALIDCALL 0x88780032
#define DSERR_PRIOLEVELNEEDED 0x88780046
#define DSERR_BADFORMAT 0x88780064
#define DSERR_NODRIVER 0x88780078
#define DSERR_ALREADYINITIALIZED 0x88780082
#define DSERR_BUFFERLOST 0x88780096
#define DSERR_OTHERAPPHASPRIO 0x887800a0
#define DSERR_UNINITIALIZED 0x887800aa

// Shows the text of a failed call; true when the call worked. Every file that calls DirectSound has its own copy.
// The names of the function and of the macro are invented; the text of the call is the program's.
static int CheckDirectSoundResult(long result, const char *call)
{
    char message[1024];

    if (result != DS_OK && result != DS_NO_VIRTUALIZATION) {
        switch (result) {
        case DSERR_ALLOCATED:
            strcpy(message, "Direct Sound : Requested resources already in use");
            break;
        case DSERR_ALREADYINITIALIZED:
            strcpy(message, "Direct Sound : Object already initialized");
            break;
        case DSERR_BADFORMAT:
            strcpy(message, "Direct Sound : Wave format not supported");
            break;
        case DSERR_BUFFERLOST:
            strcpy(message, "Direct Sound : Buffer lost and must be restored");
            break;
        case DSERR_CONTROLUNAVAIL:
            strcpy(message, "Direct Sound : Control requested not available");
            break;
        case DSERR_GENERIC:
            strcpy(message, "Direct Sound : Undetermined error");
            break;
        case DSERR_INVALIDCALL:
            strcpy(message, "Direct Sound : Invalid call for object's current state");
            break;
        case DSERR_INVALIDPARAM:
            strcpy(message, "Direct Sound : Invalid parameters passed to object");
            break;
        case DSERR_NOAGGREGATION:
            strcpy(message, "Direct Sound : Object does not support aggregation");
            break;
        case DSERR_NODRIVER:
            strcpy(message, "Direct Sound : No sound driver available");
            break;
        case DSERR_NOINTERFACE:
            strcpy(message, "Direct Sound : The requested COM interface is not available. ");
            break;
        case DSERR_OUTOFMEMORY:
            strcpy(message, "Direct Sound : Out of memory");
            break;
        case DSERR_PRIOLEVELNEEDED:
            strcpy(message, "Direct Sound : Caller does not have required priority level");
            break;
        case DSERR_UNINITIALIZED:
            strcpy(message, "Direct Sound : The IDirectSound::Initialize method has not been called or "
                            "has not been called successfully before other methods were called.");
            break;
        case DSERR_UNSUPPORTED:
            strcpy(message, "Direct Sound : Unsupported function called");
            break;
        case DSERR_OTHERAPPHASPRIO:
            strcpy(message, "Direct Sound : Another application has a higher priority level, "
                            "preventing this call from succeeding.");
            break;
        default:
            sprintf(message, "Direct Sound : Undetermined error (%d)", result);
            break;
        }
        strcat(message, "\non calling\n");
        strcat(message, call);
        SND_fn_vDisplayError(E_uwSndGenericWarning, message);
        return 0;
    }
    return 1;
}

#define CHECK_DS(call) CheckDirectSoundResult(call, #call)

#endif
