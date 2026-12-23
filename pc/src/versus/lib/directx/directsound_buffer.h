// directsound_buffer.h -- the DirectSound interfaces of the device and of a sound buffer
#ifndef VERSUS_LIB_DIRECTX_DIRECTSOUND_BUFFER_H
#define VERSUS_LIB_DIRECTX_DIRECTSOUND_BUFFER_H

#include "../../../unreal_types.h"
#include "../../core/windows_iunknown.h"

struct IDirectSoundBuffer : public IUnknown {
    virtual HRESULT __stdcall GetCaps(void *Caps) = 0;
    virtual HRESULT __stdcall GetCurrentPosition(DWORD *Play, DWORD *Write) = 0;
    virtual HRESULT __stdcall GetFormat(void *Format, DWORD Size, DWORD *Written) = 0;
    virtual HRESULT __stdcall GetVolume(long *Volume) = 0;
    virtual HRESULT __stdcall GetPan(long *Pan) = 0;
    virtual HRESULT __stdcall GetFrequency(DWORD *Frequency) = 0;
    virtual HRESULT __stdcall GetStatus(DWORD *Status) = 0;
    virtual HRESULT __stdcall Initialize(void *DirectSound, const void *Description) = 0;
    virtual HRESULT __stdcall Lock(DWORD Offset, DWORD Bytes, void **First, DWORD *FirstBytes,
                                   void **Second, DWORD *SecondBytes, DWORD Flags) = 0;
    virtual HRESULT __stdcall Play(DWORD Reserved, DWORD Priority, DWORD Flags) = 0;
    virtual HRESULT __stdcall SetCurrentPosition(DWORD Position) = 0;
    virtual HRESULT __stdcall SetFormat(const void *Format) = 0;
    virtual HRESULT __stdcall SetVolume(long Volume) = 0;
    virtual HRESULT __stdcall SetPan(long Pan) = 0;
    virtual HRESULT __stdcall SetFrequency(DWORD Frequency) = 0;
    virtual HRESULT __stdcall Stop() = 0;
    virtual HRESULT __stdcall Unlock(void *First, DWORD FirstBytes, void *Second,
                                     DWORD SecondBytes) = 0;
    virtual HRESULT __stdcall Restore() = 0;
};

struct WAVEFORMATEX;

struct DSBUFFERDESC {
    DWORD         dwSize;
    DWORD         dwFlags;
    DWORD         dwBufferBytes;
    DWORD         dwReserved;
    WAVEFORMATEX *lpwfxFormat;
    GUID          guid3DAlgorithm;
};

struct IDirectSound : public IUnknown {
    virtual HRESULT __stdcall CreateSoundBuffer(const DSBUFFERDESC *Description,
                                                IDirectSoundBuffer **Buffer, IUnknown *Outer) = 0;
    virtual HRESULT __stdcall GetCaps(void *Caps) = 0;
    virtual HRESULT __stdcall DuplicateSoundBuffer(IDirectSoundBuffer *Original,
                                                   IDirectSoundBuffer **Duplicate) = 0;
    virtual HRESULT __stdcall SetCooperativeLevel(void *Window, DWORD Level) = 0;
};

#endif
