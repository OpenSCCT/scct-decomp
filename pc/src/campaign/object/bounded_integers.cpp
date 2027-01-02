// bounded_integers.cpp -- numbers in archives that take no more bits or bytes than they need
#include "../core/archive.h"

// FArchive::SerializeInt as a function of its own (0x3d6b50): the bits of a value that is below Max, lowest first. The
// name is invented.
void SerializeBoundedInt(FArchive &Ar, DWORD &Value, DWORD Max)
{
    DWORD NewValue = 0;
    for (DWORD Mask = 1; NewValue + Mask < Max && Mask; Mask *= 2) {
        BYTE B = ((Value & Mask) != 0);
        Ar.SerializeBits(&B, 1);
        if (B)
            NewValue |= Mask;
    }
    Value = NewValue;
}

// operator<< (0x3d80b0): a number in one to five bytes. The first byte holds the sign, a bit that says whether another
// byte follows and six bits. Each other byte holds seven bits.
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
