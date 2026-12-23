// bit_archives.cpp -- bit archives: construction, marks and single values
#include "bit_archive_types.h"
#include "app_memzero.h"

// FBitWriter::FBitWriter
FBitWriter::FBitWriter(INT InMaxBits)
    : Buffer((((InMaxBits + 7) >> 3) + 15) & ~15), Num(0), Max(InMaxBits)
{
    appMemzero(&Buffer(0), Buffer.Num());
    ArIsPersistent = ArIsSaving = 1;
    ArNetVer |= 0x80000000;
}

// FBitWriter::WriteInt
void FBitWriter::WriteInt(DWORD Value, DWORD MaxValue)
{
    if (Num + appCeilLogTwo(MaxValue) <= Max) {
        DWORD NewValue = 0;
        for (DWORD Mask = 1; NewValue + Mask < MaxValue && Mask; Mask *= 2, ++Num) {
            if (Value & Mask) {
                Buffer(Num >> 3) += GShift[Num & 7];
                NewValue += Mask;
            }
        }
    } else {
        ArIsError = 1;
    }
}

// FBitWriterMark::Pop
void FBitWriterMark::Pop(FBitWriter &Writer)
{
    if (Num & 7)
        Writer.Buffer(Num >> 3) &= GMask[Num & 7];
    INT Start = (Num + 7) >> 3;
    INT End = (Writer.Num + 7) >> 3;
    appMemzero(&Writer.Buffer(Start), End - Start);
    Writer.ArIsError = Overflowed;
    Writer.Num = Num;
}

// FBitReader::FBitReader
FBitReader::FBitReader(BYTE *Src, INT CountBits)
    : Buffer((CountBits + 7) >> 3), Num(CountBits), Pos(0)
{
    ArIsPersistent = ArIsLoading = 1;
    ArNetVer |= 0x80000000;
    if (Src)
        appMemcpy(&Buffer(0), Src, (CountBits + 7) >> 3);
}

// FBitReader::SetData
void FBitReader::SetData(FBitReader &Src, INT CountBits)
{
    Num = CountBits;
    Pos = 0;
    ArIsError = 0;
    Buffer.Empty();
    Buffer.Add((CountBits + 7) >> 3);
    Src.SerializeBits(&Buffer(0), CountBits);
}

// FBitReader::ReadBit
BYTE FBitReader::ReadBit()
{
    BYTE Bit = 0;
    if (Pos < Num) {
        if (Buffer(Pos >> 3) & GShift[Pos & 7])
            Bit = 1;
        ++Pos;
    } else {
        ArIsError = 1;
    }
    return Bit;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
INT Driver_bit_archives(BYTE *Data, INT Count, FBitWriterMark &Mark)
{
    Escape(new TArray<BYTE>[2]);  // keeps the calling convention of the destructor
    FBitWriter Out(Count);
    FBitWriter Other(1024);
    Out.WriteInt(Count, 1024);
    Other.WriteInt(5, Count);
    Mark.Pop(Out);
    Mark.Pop(Other);
    FBitReader In(Data, Count);
    FBitReader Second(0, 0);
    Second.SetData(In, Count);
    In.SetData(Second, Count + 1);
    return In.ReadBit() + Second.ReadBit();
}
