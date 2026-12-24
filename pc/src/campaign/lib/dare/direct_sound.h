// direct_sound.h -- the part of the DirectSound 8 interface the sound library uses
#ifndef CAMPAIGN_LIB_DARE_DIRECT_SOUND_H
#define CAMPAIGN_LIB_DARE_DIRECT_SOUND_H

// The rebuild has no DirectX headers. The names are those of the public interface; the position of each method is the
// slot the program calls. Methods that nothing here calls only hold their slot.

struct GUID {
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

extern "C" const GUID IID_IDirectSound3DBuffer;
extern "C" const GUID IID_IDirectSound3DListener;
extern "C" const GUID IID_IDirectSoundBuffer8;
extern "C" const GUID IID_IKsPropertySet;
extern "C" const GUID DS3DALG_NO_VIRTUALIZATION;
extern "C" const GUID DS3DALG_HRTF_FULL;
extern "C" const GUID DS3DALG_HRTF_LIGHT;
#define IID_IDirectSound3DBuffer8 IID_IDirectSound3DBuffer
#define IID_IDirectSound3DListener8 IID_IDirectSound3DListener

// The Windows headers pack the wave format without holes.
#pragma pack(push, 1)
extern "C" {
#include "sound_win32.h"
}
#pragma pack(pop)

struct DSBUFFERDESC {
    unsigned long dwSize;
    unsigned long dwFlags;
    unsigned long dwBufferBytes;
    unsigned long dwReserved;
    WAVEFORMATEX *lpwfxFormat;
    GUID guid3DAlgorithm;
};

struct D3DVECTOR {
    float x;
    float y;
    float z;
};

struct DS3DLISTENER {
    unsigned long dwSize;
    D3DVECTOR vPosition;
    D3DVECTOR vVelocity;
    D3DVECTOR vOrientFront;
    D3DVECTOR vOrientTop;
    float flDistanceFactor;
    float flRolloffFactor;
    float flDopplerFactor;
};

#define DSBCAPS_PRIMARYBUFFER 0x00000001
#define DSBCAPS_LOCSOFTWARE 0x00000008
#define DSBCAPS_CTRL3D 0x00000010
#define DSBCAPS_CTRLFREQUENCY 0x00000020
#define DSBCAPS_CTRLPAN 0x00000040
#define DSBCAPS_CTRLVOLUME 0x00000080
#define DSBCAPS_GLOBALFOCUS 0x00008000
#define DSBCAPS_GETCURRENTPOSITION2 0x00010000
#define DSBCAPS_LOCDEFER 0x00040000
#define DSBPLAY_LOOPING 0x00000001
#define DSBPLAY_LOCSOFTWARE 0x00000004
#define DSBSTATUS_PLAYING 0x00000001
#define DSBSTATUS_LOOPING 0x00000004
#define DSBSTATUS_LOCHARDWARE 0x00000008
#define DSBSTATUS_TERMINATED 0x00000020
#define DSBVOLUME_MIN -10000
#define DSBVOLUME_MAX 0
#define DSSCL_PRIORITY 2
#define DS3DMODE_NORMAL 0
#define DS3DMODE_DISABLE 2
#define DS3D_IMMEDIATE 0
#define DS3D_DEFERRED 1
#define DS3D_DEFAULTMAXDISTANCE 1000000000.0f
#define DS3D_MINDOPPLERFACTOR 0.0f
#define DS3D_MAXDOPPLERFACTOR 10.0f
#define KSPROPERTY_SUPPORT_GET 1
#define KSPROPERTY_SUPPORT_SET 2

struct IUnknown {
    virtual long __stdcall QueryInterface(const GUID &riid, void **object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

struct IDirectSoundBuffer : public IUnknown {
    virtual long __stdcall GetCaps(void *caps) = 0;
    virtual long __stdcall GetCurrentPosition(unsigned long *play, unsigned long *write) = 0;
    virtual long __stdcall GetFormat(WAVEFORMATEX *format, unsigned long size, unsigned long *written) = 0;
    virtual long __stdcall GetVolume(long *volume) = 0;
    virtual long __stdcall GetPan(long *pan) = 0;
    virtual long __stdcall GetFrequency(unsigned long *frequency) = 0;
    virtual long __stdcall GetStatus(unsigned long *status) = 0;
    virtual long __stdcall Initialize(struct IDirectSound8 *device, const DSBUFFERDESC *desc) = 0;
    virtual long __stdcall Lock(unsigned long offset, unsigned long size, void **pointer1, unsigned long *size1,
                                void **pointer2, unsigned long *size2, unsigned long flags) = 0;
    virtual long __stdcall Play(unsigned long reserved, unsigned long priority, unsigned long flags) = 0;
    virtual long __stdcall SetCurrentPosition(unsigned long position) = 0;
    virtual long __stdcall SetFormat(const WAVEFORMATEX *format) = 0;
    virtual long __stdcall SetVolume(long volume) = 0;
    virtual long __stdcall SetPan(long pan) = 0;
    virtual long __stdcall SetFrequency(unsigned long frequency) = 0;
    virtual long __stdcall Stop() = 0;
    virtual long __stdcall Unlock(void *pointer1, unsigned long size1, void *pointer2, unsigned long size2) = 0;
    virtual long __stdcall Restore() = 0;
};

struct IDirectSoundBuffer8 : public IDirectSoundBuffer {
    virtual long __stdcall SetFX(unsigned long count, void *effects, unsigned long *results) = 0;
    virtual long __stdcall AcquireResources(unsigned long flags, unsigned long count, unsigned long *results) = 0;
    virtual long __stdcall GetObjectInPath(const GUID &object, unsigned long index, const GUID &riid,
                                           void **found) = 0;
};

struct IDirectSound3DBuffer : public IUnknown {
    virtual long __stdcall GetAllParameters(void *parameters) = 0;
    virtual long __stdcall GetConeAngles(unsigned long *inside, unsigned long *outside) = 0;
    virtual long __stdcall GetConeOrientation(D3DVECTOR *orientation) = 0;
    virtual long __stdcall GetConeOutsideVolume(long *volume) = 0;
    virtual long __stdcall GetMaxDistance(float *distance) = 0;
    virtual long __stdcall GetMinDistance(float *distance) = 0;
    virtual long __stdcall GetMode(unsigned long *mode) = 0;
    virtual long __stdcall GetPosition(D3DVECTOR *position) = 0;
    virtual long __stdcall GetVelocity(D3DVECTOR *velocity) = 0;
    virtual long __stdcall SetAllParameters(const void *parameters, unsigned long apply) = 0;
    virtual long __stdcall SetConeAngles(unsigned long inside, unsigned long outside, unsigned long apply) = 0;
    virtual long __stdcall SetConeOrientation(float x, float y, float z, unsigned long apply) = 0;
    virtual long __stdcall SetConeOutsideVolume(long volume, unsigned long apply) = 0;
    virtual long __stdcall SetMaxDistance(float distance, unsigned long apply) = 0;
    virtual long __stdcall SetMinDistance(float distance, unsigned long apply) = 0;
    virtual long __stdcall SetMode(unsigned long mode, unsigned long apply) = 0;
    virtual long __stdcall SetPosition(float x, float y, float z, unsigned long apply) = 0;
    virtual long __stdcall SetVelocity(float x, float y, float z, unsigned long apply) = 0;
};

struct IDirectSound3DListener : public IUnknown {
    virtual long __stdcall GetAllParameters(DS3DLISTENER *parameters) = 0;
    virtual long __stdcall GetDistanceFactor(float *factor) = 0;
    virtual long __stdcall GetDopplerFactor(float *factor) = 0;
    virtual long __stdcall GetOrientation(D3DVECTOR *front, D3DVECTOR *top) = 0;
    virtual long __stdcall GetPosition(D3DVECTOR *position) = 0;
    virtual long __stdcall GetRolloffFactor(float *factor) = 0;
    virtual long __stdcall GetVelocity(D3DVECTOR *velocity) = 0;
    virtual long __stdcall SetAllParameters(const DS3DLISTENER *parameters, unsigned long apply) = 0;
    virtual long __stdcall SetDistanceFactor(float factor, unsigned long apply) = 0;
    virtual long __stdcall SetDopplerFactor(float factor, unsigned long apply) = 0;
    virtual long __stdcall SetOrientation(float front_x, float front_y, float front_z, float top_x, float top_y,
                                          float top_z, unsigned long apply) = 0;
    virtual long __stdcall SetPosition(float x, float y, float z, unsigned long apply) = 0;
    virtual long __stdcall SetRolloffFactor(float factor, unsigned long apply) = 0;
    virtual long __stdcall SetVelocity(float x, float y, float z, unsigned long apply) = 0;
    virtual long __stdcall CommitDeferredSettings() = 0;
};

struct IDirectSound8 : public IUnknown {
    virtual long __stdcall CreateSoundBuffer(const DSBUFFERDESC *desc, IDirectSoundBuffer **buffer,
                                             IUnknown *outer) = 0;
    virtual long __stdcall GetCaps(void *caps) = 0;
    virtual long __stdcall DuplicateSoundBuffer(IDirectSoundBuffer *original, IDirectSoundBuffer **copy) = 0;
    virtual long __stdcall SetCooperativeLevel(void *window, unsigned long level) = 0;
    virtual long __stdcall Compact() = 0;
    virtual long __stdcall GetSpeakerConfig(unsigned long *config) = 0;
};

struct IKsPropertySet : public IUnknown {
    virtual long __stdcall Get(const GUID &set, unsigned long property, void *instance, unsigned long instance_size,
                               void *data, unsigned long size, unsigned long *written) = 0;
    virtual long __stdcall Set(const GUID &set, unsigned long property, void *instance, unsigned long instance_size,
                               void *data, unsigned long size) = 0;
    virtual long __stdcall QuerySupport(const GUID &set, unsigned long property, unsigned long *support) = 0;
};

#endif
