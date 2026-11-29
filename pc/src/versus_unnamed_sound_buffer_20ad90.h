// versus_unnamed_sound_buffer_20ad90.h -- a DirectSound buffer owner in the Versus audio code
#ifndef VERSUS_UNNAMED_SOUND_BUFFER_20AD90_H
#define VERSUS_UNNAMED_SOUND_BUFFER_20AD90_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" void *memset(void *Dest, int Value, unsigned int Count);

// The DirectSound declarations this unit uses, under the names the DirectX SDK gives them.
struct GUID {
    DWORD Data1;
    _WORD Data2;
    _WORD Data3;
    BYTE  Data4[8];
};

// mmreg.h declares WAVEFORMATEX with one-byte packing: it is 18 bytes.
#pragma pack(push, 1)
struct WAVEFORMATEX {
    _WORD wFormatTag;
    _WORD nChannels;
    DWORD nSamplesPerSec;
    DWORD nAvgBytesPerSec;
    _WORD nBlockAlign;
    _WORD wBitsPerSample;
    _WORD cbSize;
};
#pragma pack(pop)

struct DSBUFFERDESC {
    DWORD         dwSize;
    DWORD         dwFlags;
    DWORD         dwBufferBytes;
    DWORD         dwReserved;
    WAVEFORMATEX *lpwfxFormat;
    GUID          guid3DAlgorithm;
};

struct IUnknown {
    virtual long __stdcall QueryInterface(const GUID &Id, void **Object) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
};

struct IDirectSoundBuffer : public IUnknown {
};

struct IDirectSound : public IUnknown {
    virtual long __stdcall CreateSoundBuffer(const DSBUFFERDESC *Desc,
                                             IDirectSoundBuffer **Buffer, IUnknown *Outer) = 0;
};

extern "C" const GUID GUID_NULL;

// The function at RVA 0x2087a0 has an empty body (unit versus-leaf-2087a0); this caller passes
// it one argument. The name is a placeholder.
void UnnamedDebugHook_2087a0(INT Unknown);

// The object that holds the DirectSound device. The name is a placeholder.
struct FUnnamedSoundOwner_20ad90 {
    BYTE          unk_0[0x24];
    IDirectSound *unk_24;
};

// The owner of one sound buffer. The class name is a placeholder and the members are named by
// offset; CreateBuffer is an invented name for what the function does.
class FUnnamedSoundBuffer_20ad90 {
public:
    INT CreateBuffer();

    FUnnamedSoundOwner_20ad90 *unk_0;
    IDirectSoundBuffer        *unk_4;
    DWORD                      unk_8;       // the buffer size in bytes
    BYTE                       unk_c[0x8];
    DWORD                      unk_14;      // a fifth of the buffer size
};

#endif
