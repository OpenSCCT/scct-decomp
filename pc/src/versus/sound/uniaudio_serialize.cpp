// uniaudio_serialize.cpp -- the object references of the UNIAudio subsystem
#include "../build.h"
#include "../core/archive_bytes.h"
#include "../object/object.h"

class USound : public UObject {
};
class AActor : public UObject {
};

// One playing sound: 0x68 bytes, laid out in sound/uniaudio_subsystem.h.
struct FSoundSource {
    USound *Sound;
    BYTE    unk_4[0x64];
};

class UUNIAudioSubsystem : public UObject {
public:
    virtual void Serialize(FArchive &Ar);

    BYTE unk_28[0x68 - 0x28];
    AActor       **AmbientActors;               // +0x68, an array's data and number
    INT            NumAmbientActors;
    BYTE           unk_70[0x98];
    FSoundSource  *Sources;                     // +0x108, an array's data and number
    INT            NumSources;
};

// UUNIAudioSubsystem::Serialize
void UUNIAudioSubsystem::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        INT i;
        for (i = 0; i < NumSources; i++)
            Ar << *(UObject **)&Sources[i].Sound;
        for (i = 0; i < NumAmbientActors; i++)
            Ar << *(UObject **)&AmbientActors[i];
    }
}
