// versus_ubi_rsa_keys.h -- the public RSA key of the ubi.com online library
//
// The names are invented; the offsets and the sizes are the binary's.

#ifndef VERSUS_UBI_RSA_KEYS_H
#define VERSUS_UBI_RSA_KEYS_H

enum {
    RSA_MAX_BYTES = 128             // of a modulus
};

// UbiRsaPublicKey: a public key, which also goes over the network in this form.
struct UbiRsaPublicKey {
    unsigned int Bits;
    unsigned char Modulus[RSA_MAX_BYTES];
    unsigned char Exponent[RSA_MAX_BYTES];
};

#endif
