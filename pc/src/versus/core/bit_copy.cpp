// bit_copy.cpp -- appBitsCpy, FBitWriter::SerializeBits, FBitWriter::Serialize and more
//
// appBitsCpy -- copy a bit field while preserving the neighboring destination bits.

#include "bit_archives.h"
#include "app_memzero.h"
#include "../math/min_max.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

void appBitsCpy(BYTE *Dest, INT DestBit, BYTE *Src, INT SrcBit, INT CountBits)
{
    if (!CountBits)
        return;

    if (CountBits >= 8 && !((DestBit | SrcBit) & 7)) {
        INT CountBytes = CountBits / 8;
        INT CopiedBits = CountBytes * 8;
        appMemcpy(Dest + DestBit / 8, Src + SrcBit / 8, CountBytes);
        CountBits -= CopiedBits;
        if (!CountBits)
            return;
        DestBit += CopiedBits;
        SrcBit += CopiedBits;
    }

    // A field of up to eight bits can span two bytes at either end.
    if (CountBits <= 8) {
        INT DestIndex = DestBit / 8;
        INT SrcIndex = SrcBit / 8;
        INT LastDestBit = DestBit + CountBits - 1;
        INT LastSrcBit = SrcBit + CountBits - 1;
        INT LastDestIndex = LastDestBit / 8;
        INT LastSrcIndex = LastSrcBit / 8;
        INT DestShift = DestBit & 7;
        INT SrcShift = SrcBit & 7;
        DWORD FirstMask = 0xff << DestShift;
        DWORD LastMask = 0xfe << (LastDestBit & 7);
        DWORD Accu;
        if (SrcIndex == LastSrcIndex)
            Accu = Src[SrcIndex] >> SrcShift;
        else
            Accu = (Src[SrcIndex] >> SrcShift) | (Src[LastSrcIndex] << (8 - SrcShift));
        if (DestIndex == LastDestIndex) {
            DWORD Mask = FirstMask & ~LastMask;
            Dest[DestIndex] = (Dest[DestIndex] & ~Mask) | ((Accu << DestShift) & Mask);
        } else {
            Dest[DestIndex] = (Dest[DestIndex] & ~FirstMask) | ((Accu << DestShift) & FirstMask);
            Dest[LastDestIndex] = (Dest[LastDestIndex] & LastMask)
                | ((Accu >> (8 - DestShift)) & ~LastMask);
        }
    } else {
        // Slide the accumulator one byte at a time between the two edge masks.
        DWORD DestIndex = DestBit / 8;
        DWORD FirstMask = 0xff << (DestBit & 7);
        DWORD LastMask = 0xff << ((DestBit + CountBits) & 7);
        DWORD SrcIndex = SrcBit / 8;
        INT Shift = (DestBit & 7) - (SrcBit & 7);
        INT DestCount = (DestBit + CountBits) / 8 - DestIndex;
        INT SrcEndBit = SrcBit + CountBits;
        INT SrcCount = SrcEndBit / 8 - SrcIndex;
        DWORD ByteCount;
        DWORD Accu;

        if (Shift >= 0) {
            ByteCount = Max(DestCount, SrcCount);
            Accu = Src[SrcIndex] << Shift;
            Shift += 8;
        } else {
            Shift += 8;
            ByteCount = Max(DestCount, SrcCount - 1);
            Accu = Src[SrcIndex++] << Shift;
            Shift += 8;
            Accu = (Accu + (Src[SrcIndex] << Shift)) >> 8;
        }
        Dest[DestIndex] = (Dest[DestIndex] & ~FirstMask) | (Accu & FirstMask);
        ++SrcIndex;
        ++DestIndex;
        for (DWORD Remaining = ByteCount; Remaining > 1; --Remaining) {
            Accu = ((Src[SrcIndex++] << Shift) + Accu) >> 8;
            Dest[DestIndex++] = (BYTE)Accu;
        }
        if (LastMask != 0xff) {
            if ((DWORD)(SrcEndBit - 1) / 8 == SrcIndex)
                Accu = (Accu + (Src[SrcIndex] << Shift)) >> 8;
            else
                Accu >>= 8;
            Dest[DestIndex] = (Dest[DestIndex] & LastMask) | (Accu & ~LastMask);
        }
    }
}

// FBitWriter::SerializeBits
void FBitWriter::SerializeBits(void *Data, INT CountBits)
{
    if (Num + CountBits <= Max) {
        if (CountBits == 1) {
            if (*(BYTE *)Data & 1)
                Buffer(Num >> 3) |= GShift[Num & 7];
            ++Num;
        } else {
            appBitsCpy(&Buffer(0), Num, (BYTE *)Data, 0, CountBits);
            Num += CountBits;
        }
    } else {
        ArIsError = 1;
    }
}

// FBitWriter::Serialize
void FBitWriter::Serialize(void *Data, INT Count)
{
    INT CountBits = Count * 8;
    if (Num + CountBits <= Max) {
        appBitsCpy(&Buffer(0), Num, (BYTE *)Data, 0, CountBits);
        Num += CountBits;
    } else {
        ArIsError = 1;
    }
}

// FBitReader::SerializeBits
void FBitReader::SerializeBits(void *Data, INT CountBits)
{
    appMemzero(Data, (CountBits + 7) >> 3);
    if (Pos + CountBits <= Num) {
        if (CountBits == 1) {
            if (Buffer(Pos >> 3) & GShift[Pos & 7])
                *(BYTE *)Data |= 1;
            ++Pos;
        } else {
            appBitsCpy((BYTE *)Data, 0, &Buffer(0), Pos, CountBits);
            Pos += CountBits;
        }
    } else {
        ArIsError = 1;
    }
}
