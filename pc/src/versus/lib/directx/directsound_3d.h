// lib/directx/directsound_3d.h -- the DirectSound interfaces for sounds that have a place
//
// The order of the methods is that of the interface tables that the system's dsound.dll fills in.
#ifndef VERSUS_LIB_DIRECTX_DIRECTSOUND_3D_H
#define VERSUS_LIB_DIRECTX_DIRECTSOUND_3D_H

#include "../../math/core_math.h"
#include "directsound_buffer.h"

struct IDirectSound3DBuffer : public IUnknown {
    virtual HRESULT __stdcall GetAllParameters(void *Parameters) = 0;
    virtual HRESULT __stdcall GetConeAngles(DWORD *Inside, DWORD *Outside) = 0;
    virtual HRESULT __stdcall GetConeOrientation(FVector *Orientation) = 0;
    virtual HRESULT __stdcall GetConeOutsideVolume(long *Volume) = 0;
    virtual HRESULT __stdcall GetMaxDistance(FLOAT *Distance) = 0;
    virtual HRESULT __stdcall GetMinDistance(FLOAT *Distance) = 0;
    virtual HRESULT __stdcall GetMode(DWORD *Mode) = 0;
    virtual HRESULT __stdcall GetPosition(FVector *Position) = 0;
    virtual HRESULT __stdcall GetVelocity(FVector *Velocity) = 0;
    virtual HRESULT __stdcall SetAllParameters(const void *Parameters, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetConeAngles(DWORD Inside, DWORD Outside, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetConeOrientation(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetConeOutsideVolume(long Volume, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetMaxDistance(FLOAT Distance, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetMinDistance(FLOAT Distance, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetMode(DWORD Mode, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetPosition(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetVelocity(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
};

struct IDirectSound3DListener : public IUnknown {
    virtual HRESULT __stdcall GetAllParameters(void *Parameters) = 0;
    virtual HRESULT __stdcall GetDistanceFactor(FLOAT *Factor) = 0;
    virtual HRESULT __stdcall GetDopplerFactor(FLOAT *Factor) = 0;
    virtual HRESULT __stdcall GetOrientation(FVector *Front, FVector *Top) = 0;
    virtual HRESULT __stdcall GetPosition(FVector *Position) = 0;
    virtual HRESULT __stdcall GetRolloffFactor(FLOAT *Factor) = 0;
    virtual HRESULT __stdcall GetVelocity(FVector *Velocity) = 0;
    virtual HRESULT __stdcall SetAllParameters(const void *Parameters, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetDistanceFactor(FLOAT Factor, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetDopplerFactor(FLOAT Factor, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetOrientation(FLOAT FrontX, FLOAT FrontY, FLOAT FrontZ, FLOAT TopX,
                                             FLOAT TopY, FLOAT TopZ, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetPosition(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetRolloffFactor(FLOAT Factor, DWORD Apply) = 0;
    virtual HRESULT __stdcall SetVelocity(FLOAT X, FLOAT Y, FLOAT Z, DWORD Apply) = 0;
    virtual HRESULT __stdcall CommitDeferredSettings() = 0;
};

struct IKsPropertySet : public IUnknown {
    virtual HRESULT __stdcall Get(const GUID &Set, DWORD Id, void *Instance, DWORD InstanceBytes,
                                  void *Data, DWORD DataBytes, DWORD *Returned) = 0;
    virtual HRESULT __stdcall Set(const GUID &Set, DWORD Id, void *Instance, DWORD InstanceBytes,
                                  void *Data, DWORD DataBytes) = 0;
    virtual HRESULT __stdcall QuerySupport(const GUID &Set, DWORD Id, DWORD *Support) = 0;
};

#define DS3D_IMMEDIATE 0
#define DS3D_DEFERRED 1
#define DSBPLAY_LOOPING 1
#define DSBSTATUS_PLAYING 1

// DirectSound volumes are hundredths of a decibel below full volume.
#define DSBVOLUME_MIN -10000
#define DSBVOLUME_MAX 0

#endif // VERSUS_LIB_DIRECTX_DIRECTSOUND_3D_H
