// versus_sound_device_streams.cpp -- closing the streams that no longer play
#include "versus_sound_package_files.h"
#include "versus_app_memzero.h"

// The sound device's members this file uses. versus_uniaudio_subsystem.h has the whole class, but
// its array and object classes cannot be included beside those of the package files.
struct IUnknown {
    virtual LONG __stdcall QueryInterface(const void *Id, void **Object) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
};
struct IDirectSound3DListener : public IUnknown {
    virtual void __stdcall VirtualSlot3() = 0;
    virtual void __stdcall VirtualSlot4() = 0;
    virtual void __stdcall VirtualSlot5() = 0;
    virtual void __stdcall VirtualSlot6() = 0;
    virtual void __stdcall VirtualSlot7() = 0;
    virtual void __stdcall VirtualSlot8() = 0;
    virtual void __stdcall VirtualSlot9() = 0;
    virtual void __stdcall VirtualSlot10() = 0;
    virtual void __stdcall VirtualSlot11() = 0;
    virtual void __stdcall VirtualSlot12() = 0;
    virtual void __stdcall VirtualSlot13() = 0;
    virtual void __stdcall VirtualSlot14() = 0;
    virtual void __stdcall VirtualSlot15() = 0;
    virtual void __stdcall VirtualSlot16() = 0;
    virtual LONG __stdcall CommitDeferredSettings() = 0;
};

class USoundWithHandle : public USound {
public:
    BYTE unk_28[0x5c - 0x28];
    INT Handle;                 // 1 + the sample or stream index
};
struct FSoundSource {
    USoundWithHandle *Sound;
    BYTE unk_4[0x68 - 0x4];
};
struct FSoundStream {
    IUnknown *Buffer;
    INT FileId;                 // the reader of the sound's package, or its own file
    BYTE unk_8[4];
    UBOOL bPlaying;
    BYTE unk_10[0x20 - 0x10];
    void *Samples;
    INT Frequency;
};

// An array without a capacity field.
template<class T> class TSArray {
public:
    T *Data;
    INT ArrayNum;

    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

class FSoundDevice {
public:
    void CloseUnusedStreams();

    INT bInitialized;
    INT unk_4;
    TSArray<FSoundSource> Sources;
    BYTE unk_10[8];
    TSArray<FSoundStream> Streams;
    BYTE unk_20[0x2c - 0x20];
    IDirectSound3DListener *Listener;
};

// FSoundDevice::CloseUnusedStreams: closes each stream that has stopped and has no source left.
void FSoundDevice::CloseUnusedStreams()
{
    Listener->CommitDeferredSettings();
    for (INT i = 0; i < Streams.Num(); i++) {
        if (Streams(i).Buffer && !Streams(i).bPlaying) {
            INT j;
            for (j = 0; j < Sources.Num(); j++) {
                if (Sources(j).Sound && Sources(j).Sound->Handle - 1 == i)
                    break;
            }
            if (j == Sources.Num()) {
                Streams(i).Buffer->Release();
                Streams(i).Buffer = 0;
                GSoundPackageFiles.Close(Streams(i).FileId);
                GMalloc->Free(Streams(i).Samples);
                appMemzero(&Streams(i), sizeof(FSoundStream));
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
void Driver_Streams(FSoundDevice *A, FSoundDevice *B)
{
    Escape(&GMalloc);
    A->CloseUnusedStreams();
    B->CloseUnusedStreams();
}
