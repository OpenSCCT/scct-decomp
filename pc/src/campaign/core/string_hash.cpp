// string_hash.cpp -- the hash of a text, for the maps that are searched by text
#include "app_text.h"
#include "containers.h"

DWORD appStrihash(const TCHAR *Data);

// appStrihash: the hash of a text without regard to case. The name is that of the same function in Versus.
DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data) {
        TCHAR Ch = appToUpper(*Data++);
        BYTE B = (BYTE)Ch;
        Hash = (Hash >> 8) ^ GCRCTable[(Hash ^ B) & 0xff];
        B = (BYTE)(Ch >> 8);
        Hash = (Hash >> 8) ^ GCRCTable[(Hash ^ B) & 0xff];
    }
    return Hash;
}

// GetTypeHash: the hash of a string as the key of a map. The name is invented; the maps of config_cache.cpp use it.
DWORD GetTypeHash(const FString &Key)
{
    return appStrihash(*Key);
}
