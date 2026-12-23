// analog_track_link.cpp -- the key array serializers AnalogTrack calls, as link context
//
// Never a unit of its own, only ltcg_context. The bodies follow the recorded units in
// mesh/skeletal_archives.cpp, mesh/mesh_archives_empty_2.cpp, particles/sprite_emitter.cpp,
// static_mesh/static_mesh_arrays_remove_2.cpp, mesh/skeletal_archives_archive.cpp,
// render/render_resource_archives.cpp and mesh/analog_track.cpp.
#include "analog_track_types.h"
#include "../core/compact_index.inl"

extern "C" __declspec(dllimport) double floor(double);

// Plain element arrays are serialized as one block, allocated under this label.

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

#include "../core/element_array_archive.inl"

template FArchive &operator<<(FArchive &Ar, TArray<FQuat> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FLOAT> &Array);

template <> FArchive &operator<<(FArchive &Ar, TArray<FVector> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FVector), Array.ArrayMax * sizeof(FVector));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(FVector), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.FArray::Realloc(sizeof(FVector));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(FVector));
    return Ar;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<FCompressedQuatKey> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FCompressedQuatKey),
                  Array.ArrayMax * sizeof(FCompressedQuatKey));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(FCompressedQuatKey),
                                         L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.FArray::Realloc(sizeof(FCompressedQuatKey));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(FCompressedQuatKey));
    return Ar;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<FCompressedVectorKey> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(FCompressedVectorKey),
                  Array.ArrayMax * sizeof(FCompressedVectorKey));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(FCompressedVectorKey),
                                         L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.FArray::Realloc(sizeof(FCompressedVectorKey));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(FCompressedVectorKey));
    return Ar;
}

template <> FArchive &operator<<(FArchive &Ar, TArray<short> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(short), Array.ArrayMax * sizeof(short));
    Ar << AR_INDEX(Array.ArrayNum);
    if (Ar.IsLoading()) {
        Array.ArrayMax = Array.ArrayNum;
        if (!Array.Data) {
            if (!Array.ArrayMax)
                return Ar;
            Array.Data = GMalloc->Malloc(Array.ArrayMax * sizeof(short), L"operator<<(TArray)");
        } else if (Array.ArrayMax) {
            Array.FArray::Realloc(sizeof(short));
        } else {
            Array.ArrayNum = 0;
            Array.ArrayMax = 0;
            GMalloc->Free(Array.Data);
            Array.Data = 0;
            return Ar;
        }
    }
    Ar.Serialize(Array.Data, Array.ArrayNum * sizeof(short));
    return Ar;
}

inline INT FloorToInt(FLOAT Value) { return (INT)floor(Value); }

__declspec(noinline) void FCompressedVectorKey::Set(const FVector &Position)
{
    X = Clamp(FloorToInt(Position.X * 32.f), -32767, 32767);
    Y = Clamp(FloorToInt(Position.Y * 32.f), -32767, 32767);
    Z = Clamp(FloorToInt(Position.Z * 32.f), -32767, 32767);
}
