// sound_object.cpp -- Engine.Sound: its wave file, its length and its start
//
// The file was compiled without optimisation, except for the constructor and GetDuration. The
// inline members that its functions call were optimised.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "wave_mod_info.h"
#include "sound.h"
#include "audio_subsystem.h"
#include "../core/array_construct.h"
#include "../core/lazy_array_load.h"

// This file is not optimised, and retail has the access in line.
template<> __forceinline BYTE &TArray<BYTE>::operator()(INT Index)
{
    return ((BYTE *)Data)[Index];
}

void appMemcpy(void *Dest, const void *Src, INT Count);

template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return (void *)Mem; }
inline void operator delete(void *, EInternal *) {}

// USound::InternalConstructor
void USound::InternalConstructor(void *Mem)
{
    new ((EInternal *)Mem) USound;
}

// USound::USound
__declspec(noinline) USound::USound()
    : RawData(this)
{
    Handle = 0;
    Duration = -1.f;
    Volume = 1.f;
}

// USound::GetDuration
FLOAT USound::GetDuration()
{
    if (Duration < 0.f)
        Duration = RawData.GetPeriod();
    return Duration;
}

#pragma optimize("", off)

// FSoundData::Load
void FSoundData::Load()
{
    UBOOL bLoaded = SavedPos > 0;
    TLazyArray<BYTE>::Load();
    if (bLoaded && Owner->FileType != FName(NAME_PS2)) {
        Owner->Duration = GetPeriod();
        INT Force8Bit = 0;
        INT ForceHalve = 0;
        if (GAudio && GAudio->IsLowQualitySound()) {
            Force8Bit = 1;
            ForceHalve = 1;
        }
        DWORD MinRate = 22050;
        if (Force8Bit || ForceHalve) {
            FWaveModInfo WaveInfo;
            if (WaveInfo.ReadWaveInfo(*this) && WaveInfo.SampleDataSize > 4) {
                UBOOL Convert8 = Force8Bit && *WaveInfo.pBitsPerSample == 16;
                UBOOL Halve = ForceHalve && *WaveInfo.pSamplesPerSec >= MinRate;
                if (Convert8 && Halve)
                    WaveInfo.HalveReduce16to8();
                else if (Convert8 && !Halve)
                    WaveInfo.Reduce16to8();
                else if (Halve)
                    WaveInfo.HalveRate();
                WaveInfo.UpdateWave(*this);
            }
        }
        Owner->OriginalSize = Num();
        if (GAudio)
            GAudio->RegisterSound(Owner);
    } else if (bLoaded && Owner->FileType == FName(NAME_PS2)) {
        Owner->Duration = GetPeriod();
        Owner->OriginalSize = Num();
        if (GAudio)
            GAudio->RegisterSound(Owner);
    }
}

// FSoundData::GetPeriod
FLOAT FSoundData::GetPeriod()
{
    FLOAT Period = 0.f;
    if (Owner->FileType != FName(NAME_PS2)) {
        TLazyArray<BYTE>::Load();
        FWaveModInfo WaveInfo;
        if (WaveInfo.ReadWaveInfo(*this)) {
            INT BitsPerSec =
                *WaveInfo.pChannels * *WaveInfo.pBitsPerSample * *WaveInfo.pSamplesPerSec;
            if (BitsPerSec)
                Period = *WaveInfo.pWaveDataSize * 8.f / BitsPerSec;
        }
        return Period;
    } else {
        TLazyArray<BYTE>::Load();
        appMemcpy(&Period, &(*this)(4), 4);
        return Period;
    }
}

// USound::PostLoad
void USound::PostLoad()
{
    UObject::PostLoad();
}
#pragma optimize("", on)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SoundData(FSoundData *Data)
{
    TLazyArray<BYTE> Bytes; // its table makes Load keep the ordinary convention
    Escape(&GAudio);
    Escape(&Bytes);
    Data->FSoundData::Load();
    Data->GetPeriod();
}
void Driver_InternalConstructor(void *Mem)
{
    Escape((void *)&USound::InternalConstructor);
    USound::InternalConstructor(Mem);
}
