// dare_audio_requests.cpp -- UDareAudioSubsystem: sounds that wait for their time
#include "dare_audio_subsystem.h"

// UDareAudioSubsystem::AddSoundRequest: a sound starts after a delay
void UDareAudioSubsystem::AddSoundRequest(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Delay, FLOAT dbValue,
                                          INT Mask)
{
    FDareDelayedRequest *Request = new (L"DareAudioInternalDataDelayedReq") FDareDelayedRequest;
    Request->Actor = Actor;
    Request->Sound = Sound;
    Request->Delay = Delay;
    Request->Slot = Slot;
    Request->RequestTime = EngineSeconds();

    Request->dbValue = dbValue;
    Request->bMasking = Mask;
    Requests.AddItem(Request);
}

// UDareAudioSubsystem::FlushRequests: forgets the waiting sounds of an actor
void UDareAudioSubsystem::FlushRequests(AActor *Actor)
{
    for (INT i = 0; i < Requests.Num(); i++) {
        FDareDelayedRequest *Request = Requests(i);
        if (Request->Actor == Actor) {
            Requests.RemoveItem(Request);
            delete Request;
            i--;
        }
    }
}

// UDareAudioSubsystem::StartRequests: starts the sounds whose delay is over. The name is invented.
void UDareAudioSubsystem::StartRequests()
{
    DOUBLE Now = EngineSeconds();
    for (INT i = 0; i < Requests.Num(); i++) {
        FDareDelayedRequest *Request = Requests(i);
        if (Now - Request->RequestTime > Request->Delay) {
            PlaySound(Request->Actor, Request->Sound, Request->Slot, 0.0f, 0, Request->dbValue, Request->bMasking);

            Requests.RemoveItem(Request);
            delete Request;
            i--;
        }
    }
}
