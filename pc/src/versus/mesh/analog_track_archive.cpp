// analog_track_archive.cpp -- archiving one bone's animation keys
#include "analog_track_types.h"

// FAKEMATCH: the original is FArray::Add(Count, sizeof(T)) (0x44e0), which the link expanded here.
// The body is written out so that the other users of FArray::Add keep calling it.
template <class T> inline INT AddInPlace(TArray<T> &Array, INT Count)
{
    INT Index = Array.ArrayNum;
    if ((Array.ArrayNum += Count) > Array.ArrayMax) {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 32;
        if (!Array.Data)
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(T), L"FArray::Add");
        else
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * sizeof(T), L"FArray");
    }
    return Index;
}

// AnalogTrack's serializer. Packages before version 152 hold uncompressed keys.
FArchive &operator<<(FArchive &Ar, AnalogTrack &Track)
{
    if (Ar.IsLoading()) {
        if (Ar.Ver() < 152) {
            TArray<FQuat> KeyQuat;
            TArray<FVector> KeyPos;
            TArray<FLOAT> KeyTime;
            Ar << Track.Flags << KeyQuat << KeyPos << KeyTime;
            INT i;
            Track.KeyQuat.AddZeroed(KeyQuat.Num());
            for (i = 0; i < KeyQuat.Num(); i++)
                Track.KeyQuat(i).Set(KeyQuat(i));
            Track.KeyPos.AddZeroed(KeyPos.Num());
            for (i = 0; i < KeyPos.Num(); i++)
                Track.KeyPos(i).Set(KeyPos(i));
            INT NumTimes = KeyTime.Num();
            INT First = AddInPlace(Track.KeyTime, NumTimes);
            appMemzero(&Track.KeyTime(First), NumTimes * sizeof(short));
            for (i = 0; i < KeyTime.Num(); i++)
                Track.KeyTime(i) = (short)KeyTime(i);
            return Ar;
        }
        return Ar << Track.Flags << Track.KeyQuat << Track.KeyPos << Track.KeyTime;
    }
    return Ar << Track.Flags << Track.KeyQuat << Track.KeyPos << Track.KeyTime;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_AnalogTrack(FArchive &Ar, AnalogTrack *Tracks)
{
    Escape(&GMalloc);
    Ar << Tracks[0];
    Ar << Tracks[1];
}
