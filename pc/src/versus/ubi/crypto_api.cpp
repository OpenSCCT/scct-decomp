// crypto_api.cpp -- the maps that own the digests, the generators and the ciphers the
// ubi.com library hands out
#include "rsa.h"
#include "pointer_map_range.h"

template class clPointerMap<void*, HashAlgorithm*>;
template class clPointerMap<void*, PRNGAlgorithm*>;
template class clPointerMap<void*, CryptoAlgorithm*>;
template class clPointerMap<void*, PKCAlgorithm*>;
