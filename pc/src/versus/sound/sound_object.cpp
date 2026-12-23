// sound_object.cpp -- FSoundData::Load (0xe47e0) and FSoundData::GetPeriod (0xe4a40)
//
// Both functions were compiled without optimisation. The inline members they call were not.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "wave_mod_info.h"
#include "../core/containers.h"
#include "../core/lazy_array.h"
#include "audio_subsystem.h"

// This file is not optimised, and retail has the access in line.
template<> __forceinline BYTE &TArray<BYTE>::operator()(INT Index)
{
    return ((BYTE *)Data)[Index];
}

void appMemcpy(void *Dest, const void *Src, INT Count);

template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

// TLazyArray<T>::Load, 0xa8e50 for bytes. Its local keeps a slot in the frame of each caller here.
template <class T> inline void TLazyArray<T>::Load()
{
    if (SavedPos > 0) {
        INT PushedPos = SavedAr->Tell();
        SavedAr->Seek(SavedPos);
        *SavedAr << (TArray<T> &)*this;
        SavedPos *= -1;
        SavedAr->Seek(PushedPos);
    }
}

class USound {
public:
    BYTE  unk_00[0x44];
    FName FileType;     // 0x44
    BYTE  unk_48[0xc];
    INT   OriginalSize; // 0x54
    FLOAT Duration;     // 0x58
};

#define SLOT(n) virtual void VirtualSlot##n();

#undef SLOT

class FSoundData : public TLazyArray<BYTE> {
public:
    void Load();
    FLOAT GetPeriod();

    USound *Owner; // 0x18
};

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
