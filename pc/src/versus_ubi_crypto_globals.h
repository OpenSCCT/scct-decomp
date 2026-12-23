// versus_ubi_crypto_globals.h -- the maps that own the algorithms the ubi.com library handed out
//
// The names of the maps are invented.
#ifndef VERSUS_UBI_CRYPTO_GLOBALS_H
#define VERSUS_UBI_CRYPTO_GLOBALS_H

#include "versus_ubi_pointer_map.h"
#include "versus_ubi_rsa.h"

typedef clPointerMap<void*, HashAlgorithm*> UbiHashMap;
typedef clPointerMap<void*, PRNGAlgorithm*> UbiRandomMap;
typedef clPointerMap<void*, CryptoAlgorithm*> UbiCipherMap;
typedef clPointerMap<void*, PKCAlgorithm*> UbiPublicKeyMap;

extern UbiHashMap* GUbiHashes;                  // 0x10c74f3c
extern UbiRandomMap* GUbiRandoms;               // 0x10c74f40
extern UbiCipherMap* GUbiCiphers;               // 0x10c74f44
extern UbiPublicKeyMap* GUbiPublicKeyCiphers;   // 0x10c74f48

#endif
