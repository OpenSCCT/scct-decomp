// crypto_globals.h -- the maps that own the algorithms the ubi.com library handed out
//
// The names of the maps are invented.
#ifndef CAMPAIGN_UBI_CRYPTO_GLOBALS_H
#define CAMPAIGN_UBI_CRYPTO_GLOBALS_H

#include "pointer_map.h"
#include "rsa.h"

typedef clPointerMap<void*, HashAlgorithm*> UbiHashMap;
typedef clPointerMap<void*, PRNGAlgorithm*> UbiRandomMap;
typedef clPointerMap<void*, CryptoAlgorithm*> UbiCipherMap;
typedef clPointerMap<void*, PKCAlgorithm*> UbiPublicKeyMap;

extern UbiHashMap* GUbiHashes;
extern UbiRandomMap* GUbiRandoms;
extern UbiCipherMap* GUbiCiphers;
extern UbiPublicKeyMap* GUbiPublicKeyCiphers;

#endif
