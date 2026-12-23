// versus_ubi_crypto_maps.cpp -- the maps that own the digests, the generators and the ciphers the
// ubi.com library hands out
#include "versus_ubi_rsa.h"
#include "versus_ubi_pointer_map_range.h"

template class clPointerMap<void*, HashAlgorithm*>;
template class clPointerMap<void*, PRNGAlgorithm*>;
template class clPointerMap<void*, CryptoAlgorithm*>;
template class clPointerMap<void*, PKCAlgorithm*>;
