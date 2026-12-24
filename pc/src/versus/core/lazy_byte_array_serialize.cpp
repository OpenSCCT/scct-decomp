// lazy_byte_array_serialize.cpp -- writing and reading a lazy array of bytes
//
// Files from version 0xaf on hold the bytes in place. Older ones begin with the position behind
// them, and the bytes stay in the file until somebody asks for them.
#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "archive.h"
#include "core_globals.h"
#include "../classes/object_globals.h"
#include "containers.h"
#include "lazy_array.h"

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

// Frees the storage of an array. The name is ours.
void FreeArray(FArray &Array);

// Scaffolding for the link, not part of the unit: two functions it calls, for the registers their
// arguments arrive in.
#pragma auto_inline(off)
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&I.Value, 4);
    } else {
        INT Original = I.Value;
        DWORD V = Original >= 0 ? Original : -Original;
        BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40) {
            V >>= 6;
            BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B1;
            if (B1 & 0x80) {
                V >>= 7;
                BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B2;
                if (B2 & 0x80) {
                    V >>= 7;
                    BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                    Ar << B3;
                    if (B3 & 0x80) {
                        V >>= 7;
                        BYTE B4 = V;
                        Ar << B4;
                        I.Value = B4;
                    }
                    I.Value = (I.Value << 7) + (B3 & 0x7f);
                }
                I.Value = (I.Value << 7) + (B2 & 0x7f);
            }
            I.Value = (I.Value << 7) + (B1 & 0x7f);
        }
        I.Value = (I.Value << 6) + (B0 & 0x3f);
        if (B0 & 0x80)
            I.Value = -I.Value;
    }
    return Ar;
}

FArchive &operator<<(FArchive &Ar, TArray<BYTE> &A)
{
    Ar.CountBytes(A.ArrayNum, A.ArrayMax);
    Ar << AR_INDEX(A.ArrayNum);
    if (Ar.IsLoading()) {
        A.ArrayMax = A.ArrayNum;
        if (!A.Data) {
            if (!A.ArrayNum)
                return Ar;
            A.Data = GMalloc->Malloc(A.ArrayNum, L"TArray<BYTE>");
        } else if (A.ArrayNum) {
            A.Realloc(1);
        } else {
            FreeArray(A);
            return Ar;
        }
    }
    Ar.Serialize(A.Data, A.ArrayNum);
    return Ar;
}
#pragma auto_inline(on)

// operator<<(FArchive &, TLazyArray<BYTE> &)
FArchive &operator<<(FArchive &Ar, TLazyArray<BYTE> &This)
{
    if (Ar.IsLoading()) {
        INT SeekPos = 0;
        if (Ar.Ver() <= 61) {
            Ar.AttachLazyLoader(&This);
            INT SkipCount;
            Ar << AR_INDEX(SkipCount);
            // This game drops the old-format skip: the position is read and discarded.
            Ar.Tell();
            return Ar;
        }
        if (Ar.Ver() >= 0xaf) {
            INT Skip;
            Ar << Skip << (TArray<BYTE> &)This;
            return Ar;
        }
        Ar << SeekPos;
        if (GUglyHackFlags & 8)
            Ar << (TArray<BYTE> &)This;
        else
            Ar.AttachLazyLoader(&This);
        if (!GLazyLoad)
            This.Load();
        Ar.Seek(SeekPos);
    } else if (Ar.IsSaving() && Ar.Ver() > 61) {
        if (Ar.Ver() >= 0xaf) {
            INT Skip = 0;
            Ar << Skip << (TArray<BYTE> &)This;
        } else {
            // Save out count for skipping over this data.
            INT CountPos = Ar.Tell();
            Ar << CountPos << (TArray<BYTE> &)This;
            INT EndPos = Ar.Tell();
            Ar.Seek(CountPos);
            Ar << EndPos;
            Ar.Seek(EndPos);
        }
    } else {
        Ar << (TArray<BYTE> &)This;
    }
    return Ar;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SerializeLazyBytes(FArchive *Ar, TLazyArray<BYTE> *Bytes)
{
    Escape(&GLazyLoad);
    Escape(&GUglyHackFlags);
    *Ar << *Bytes;
}
