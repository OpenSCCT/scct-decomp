// versus_sound_data_load.cpp -- FSoundData::Load (0xe47e0) and FSoundData::GetPeriod (0xe4a40)
//
// Both functions were compiled without optimisation. The inline members they call were not.
typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

void appMemcpy(void *Dest, const void *Src, INT Count);

// Index of the hard-coded name "PS2".
enum EName { NAME_PS2 = 0x224 };

class FName {
public:
    FName(EName N);
    UBOOL operator==(const FName &Other) const;
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }

    INT Index;
};

class FArray {
public:
    __forceinline INT Num() const { return ArrayNum; }

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    __forceinline T &operator()(INT i) { return ((T *)Data)[i]; }
};

class FArchive;

class FLazyLoader {
public:
    virtual void Load() = 0;
    virtual void Unload() = 0;

    FArchive *SavedAr;
    INT       SavedPos;
};

template <class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    void Load();
    void Unload();

    // FAKEMATCH: the original is an inline step around Load with one local that this build never
    // uses. The stack frames of both callers hold its slot; its name and purpose are unknown.
    __forceinline void LoadNow()
    {
        INT Unused;
        TLazyArray<T>::Load();
    }
};

class USound {
public:
    BYTE  unk_00[0x44];
    FName FileType;     // 0x44
    BYTE  unk_48[0xc];
    INT   OriginalSize; // 0x54
    FLOAT Duration;     // 0x58
};

#define SLOT(n) virtual void VirtualSlot##n();

class UAudioSubsystem {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25)
    virtual void RegisterSound(USound *Sound); // slot 26
    SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46)
    virtual UBOOL LowQualitySound(); // slot 47, name invented from its use here
};
#undef SLOT
extern UAudioSubsystem *GAudio;

// Pointers into a RIFF wave file held in memory.
class FWaveModInfo {
public:
    FWaveModInfo()
    {
        NoiseGate = 0;
        SampleLoopsNum = 0;
    }
    UBOOL ReadWaveInfo(TArray<BYTE> &WavData);
    UBOOL UpdateWave(TArray<BYTE> &WavData);
    void Reduce16to8();
    void HalveRate();
    void HalveReduce16to8();

    _WORD *pFormatTag;
    DWORD *pSamplesPerSec;
    DWORD *pAvgBytesPerSec;
    _WORD *pBlockAlign;
    _WORD *pBitsPerSample;
    _WORD *pChannels;
    DWORD  OldBitsPerSample;
    DWORD *pWaveDataSize;
    DWORD *pMasterSize;
    BYTE  *SampleDataStart;
    BYTE  *SampleDataEnd;
    DWORD  SampleDataSize;
    BYTE  *WaveDataEnd;
    INT    SampleLoopsNum;
    void  *pSampleLoop;
    DWORD  NewDataSize;
    UBOOL  NoiseGate;
    DWORD  unk_44;
};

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
    LoadNow();
    if (bLoaded && Owner->FileType != FName(NAME_PS2)) {
        Owner->Duration = GetPeriod();
        INT Force8Bit = 0;
        INT ForceHalve = 0;
        if (GAudio && GAudio->LowQualitySound()) {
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
        LoadNow();
        FWaveModInfo WaveInfo;
        if (WaveInfo.ReadWaveInfo(*this)) {
            INT BitsPerSec =
                *WaveInfo.pChannels * *WaveInfo.pBitsPerSample * *WaveInfo.pSamplesPerSec;
            if (BitsPerSec)
                Period = *WaveInfo.pWaveDataSize * 8.f / BitsPerSec;
        }
        return Period;
    } else {
        LoadNow();
        appMemcpy(&Period, &(*this)(4), 4);
        return Period;
    }
}
#pragma optimize("", on)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SoundData(FSoundData *Data)
{
    Escape(&GAudio);
    Data->FSoundData::Load();
    Data->GetPeriod();
}
