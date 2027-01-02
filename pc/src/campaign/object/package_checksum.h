// package_checksum.h -- one number for the versions of a package and of the packages it needs
#ifndef CAMPAIGN_OBJECT_PACKAGE_CHECKSUM_H
#define CAMPAIGN_OBJECT_PACKAGE_CHECKSUM_H

#include "../core/windows_types.h"

#define CRC32_POLYNOMIAL 0xedb88320

// A CRC-32 over the low bytes of a text. The objects share one table. The class and its names are invented.
class FTextChecksum {
public:
    FTextChecksum();                                    // 0x402800
    virtual ~FTextChecksum();                           // 0x402900
    DWORD Calculate(const TCHAR *Text, INT Length);     // 0x402950
    DWORD GetChecksum() const { return ~Crc; }

    DWORD *Table;
    INT   *TableUsers;
    DWORD  Crc;

    static INT    SharedTableUsers;                     // 0x11316a0c
    static DWORD *SharedTable;                          // 0x11316a10
};

#endif // CAMPAIGN_OBJECT_PACKAGE_CHECKSUM_H
