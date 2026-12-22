// versus_analog_track_archive.cpp -- archiving one bone's animation keys
#include "versus_analog_track_types.h"

inline FArchive &operator<<(FArchive &Ar, DWORD &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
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
            INT First = Track.KeyTime.Add(NumTimes);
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
