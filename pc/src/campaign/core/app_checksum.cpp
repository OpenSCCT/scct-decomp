// app_checksum.cpp -- memory tests and exchanges, the CRC of memory and text, and the logarithm to base two

#include "app_memory.h"
#include "app_text.h"

// The CRC of each byte at the top of a word
extern DWORD GCRCTable[256];

// The next logarithm to base two of 0 to 256. The name is invented.
extern BYTE GLogTwoTable[257];          // 0x11252a28

// appMemIsZero: whether Count bytes are all zero. The name is invented.
UBOOL appMemIsZero(const void *Data, INT Count)
{
    const BYTE *Byte = (const BYTE *)Data;
    while (Count-- > 0)
        if (*Byte++)
            return 0;
    return 1;
}

// appMemswap: exchanges two pieces of memory. The name is that of the same function in Versus.
void appMemswap(void *A, void *B, DWORD Size)
{
    void *Temp = appAlloca(Size);
    appMemcpy(Temp, A, Size);
    appMemcpy(A, B, Size);
    appMemcpy(B, Temp, Size);
}

// appMemCrc: the CRC of Length bytes. The name is that of the same function in Versus.
DWORD appMemCrc(const void *Data, INT Length, DWORD Crc)
{
    const BYTE *Bytes = (const BYTE *)Data;
    Crc = ~Crc;
    for (INT i = 0; i < Length; i++)
        Crc = (Crc << 8) ^ GCRCTable[(Crc >> 24) ^ Bytes[i]];
    return ~Crc;
}

// appStrCrc: the CRC of a text. The name is that of the same function in Versus.
DWORD appStrCrc(const TCHAR *Data)
{
    INT Length = appStrlen(Data);
    DWORD Crc = 0xffffffff;
    for (INT i = 0; i < Length; i++) {
        DWORD Ch = Data[i];
        Crc = (Crc << 8) ^ GCRCTable[(Crc >> 24) ^ (Ch & 255)];
        Crc = (Crc << 8) ^ GCRCTable[(Crc >> 24) ^ (Ch >> 8)];
    }
    return ~Crc;
}

// appStrCrcCaps: the CRC of a text in capitals. The name is that of the same function in Versus.
DWORD appStrCrcCaps(const TCHAR *Data)
{
    INT Length = appStrlen(Data);
    DWORD Crc = 0xffffffff;
    for (INT i = 0; i < Length; i++) {
        TCHAR Ch = appToUpper(Data[i]);
        Crc = (Crc << 8) ^ GCRCTable[(Crc >> 24) ^ (Ch & 255)];
        Crc = (Crc << 8) ^ GCRCTable[(Crc >> 24) ^ (Ch >> 8)];
    }
    return ~Crc;
}

// appCeilLogTwo: how many bits it takes to count to Value. The name is that of the same function in Versus.
BYTE appCeilLogTwo(DWORD Value)
{
    if (--Value == 0xffffffff)
        return 0;
    BYTE Shift = Value <= 0x10000 ? (Value <= 0x100 ? 0 : 8) : (Value <= 0x1000000 ? 16 : 24);
    return Shift + GLogTwoTable[Value >> Shift];
}
