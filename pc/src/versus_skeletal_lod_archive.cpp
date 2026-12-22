// versus_skeletal_lod_archive.cpp -- a skeletal mesh's levels of detail in a package
#include "versus_skeletal_lod_types.h"

// 0xc2710: a level of detail
FArchive &operator<<(FArchive &Ar, FStaticLODModel &Model)
{
    Ar << Model.unk_0;
    Ar << Model.unk_c;
    Ar << Model.unk_18;
    Ar << Model.unk_1c;
    Ar << Model.unk_28;
    Ar << Model.unk_34;
    Ar << Model.unk_50;
    Ar << Model.unk_6c;
    Ar << Model.unk_98;
    Ar << Model.unk_b0;
    Ar << Model.unk_c8;
    Ar << Model.unk_e0;
    Ar << Model.unk_f8[0];
    Ar << Model.unk_f8[1];
    Ar << Model.unk_f8[2];
    Ar << Model.unk_f8[3];
    Ar << Model.unk_f8[4];
    Ar << Model.unk_f8[5];
    return Ar;
}

// 0xc2cf0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCollisionRecord_14 &Record)
{
    Ar << Record.unk_0 << Record.unk_4 << Record.unk_10 << Record.unk_8;
    if (Ar.ArLicenseeVer < 9)
        Record.unk_c = 1;
    else
        Ar.Serialize(&Record.unk_c, sizeof(Record.unk_c));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, FWordPair &Pair)
{
    return Ar << Pair.unk_0 << Pair.unk_2;
}

// 0xc1420
template FArchive &operator<<(FArchive &Ar, TArray<FWordPair> &Array);

// Scaffolding for the link, not part of the unit.
void Driver_LodArchive(FArchive *Ar, TArray<FStaticLODModel> *Models,
                       TArray<FCollisionRecord_14> *Records, TArray<FWordPair> *Pairs)
{
    *Ar << *Models;
    *Ar << *Records;
    *Ar << *Pairs;
}
