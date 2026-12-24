// lazy_array.h -- FLazyLoader and TLazyArray, an array that is read from its archive on demand
#ifndef CAMPAIGN_CORE_LAZY_ARRAY_H
#define CAMPAIGN_CORE_LAZY_ARRAY_H

#include "archive.h"
#include "containers.h"

extern UBOOL GLazyLoad;             // 0x112327c8: 0 reads every lazy array at once
extern DWORD GUglyHackFlags;        // 0x1123278c

// 0xc bytes. ULinkerLoad::DetachAllLazyLoaders proves Load and both members, the tables of the arrays of UStaticMesh
// (0x110ce194, 0x110ce19c) prove Unload.
class FLazyLoader {
public:
    FLazyLoader() : SavedAr(0), SavedPos(0) {}
    virtual void Load() = 0;
    virtual void Unload() = 0;

    FArchive *SavedAr;                      // the archive that still holds the data, or 0
    INT       SavedPos;                     // of the data; negative once it has been loaded
};

// 0x18 bytes, proved by the two arrays of UStaticMesh. The compiler puts FLazyLoader first in memory for its table;
// the constructors run in the order written here.
template<class T> class TLazyArray : public TArray<T>, public FLazyLoader {
public:
    TLazyArray(INT InNum = 0) : TArray<T>(InNum) {}
    ~TLazyArray()
    {
        if (SavedAr)
            SavedAr->DetachLazyLoader(this);
    }
    void Load()
    {
        if (SavedPos > 0) {
            INT PushedPos = SavedAr->Tell();
            SavedAr->Seek(SavedPos);
            *SavedAr << (TArray<T> &)*this;
            SavedPos *= -1;
            SavedAr->Seek(PushedPos);
        }
    }
    void Unload()
    {
        if (SavedPos < 0) {
            Empty();
            SavedPos *= -1;
        }
    }

    // The data stands behind the position of its end, so that a reader can skip it.
    friend FArchive &operator<<(FArchive &Ar, TLazyArray &Array)
    {
        if (Ar.IsLoading()) {
            INT SeekPos = 0;
            Ar << SeekPos;
            if (GUglyHackFlags & 8)
                Ar << (TArray<T> &)Array;
            else
                Ar.AttachLazyLoader(&Array);
            if (!GLazyLoad)
                Array.Load();
            Ar.Seek(SeekPos);
        } else if (Ar.IsSaving()) {
            INT CountPos = Ar.Tell();
            Ar << CountPos << (TArray<T> &)Array;
            INT EndPos = Ar.Tell();
            Ar.Seek(CountPos);
            Ar << EndPos;
            Ar.Seek(EndPos);
        } else {
            Ar << (TArray<T> &)Array;
        }
        return Ar;
    }
};

#endif // CAMPAIGN_CORE_LAZY_ARRAY_H
