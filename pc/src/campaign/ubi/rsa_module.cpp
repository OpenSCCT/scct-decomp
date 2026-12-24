// rsa_module.cpp -- the RSA cipher of the ubi.com online library behind its interface
#include "rsa.h"

// PKCModule_RSA::PKCModule_RSA
PKCModule_RSA::PKCModule_RSA()
    : PKCAlgorithm( Rsa )
{
    Cipher = new RSA;
}

// PKCModule_RSA::~PKCModule_RSA
PKCModule_RSA::~PKCModule_RSA()
{
    if ( Cipher != 0 ) {
        delete Cipher;
    }
    Cipher = 0;
}

// PKCModule_RSA::AddRandom
int PKCModule_RSA::AddRandom( UbiRandomState* Random, const unsigned char* Data,
    unsigned int Size )
{
    return Cipher->AddRandom( Random, Data, Size );
}

// PKCModule_RSA::GenerateKeys
unsigned char PKCModule_RSA::GenerateKeys( UbiRsaPublicKey* PublicKey,
    UbiRsaPrivateKey* PrivateKey, UbiRsaKeyRequest* Request, UbiRandomState* Random )
{
    return Cipher->GenerateKeys( PublicKey, PrivateKey, Request, Random );
}

// PKCModule_RSA::PublicEncrypt
bool PKCModule_RSA::PublicEncrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key,
    UbiRandomState* Random )
{
    return Cipher->PublicEncrypt( Data, Size, Output, OutputSize, Key, Random );
}

// PKCModule_RSA::PrivateEncrypt
bool PKCModule_RSA::PrivateEncrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key )
{
    return Cipher->PrivateEncrypt( Data, Size, Output, OutputSize, Key );
}

// PKCModule_RSA::PublicDecrypt
bool PKCModule_RSA::PublicDecrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize, UbiRsaPublicKey* Key )
{
    return Cipher->PublicDecrypt( Data, Size, Output, OutputSize, Key );
}

// PKCModule_RSA::PrivateDecrypt
bool PKCModule_RSA::PrivateDecrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize, UbiRsaPrivateKey* Key )
{
    return Cipher->PrivateDecrypt( Data, Size, Output, OutputSize, Key );
}

// PKCModule_RSA::InitRandom
int PKCModule_RSA::InitRandom( UbiRandomState* Random )
{
    return Cipher->InitRandom( Random );
}

// PKCModule_RSA::ClearRandom
int PKCModule_RSA::ClearRandom( UbiRandomState* Random )
{
    return Cipher->ClearRandom( Random );
}

// PKCModule_RSA::GetRandomBytesNeeded
int PKCModule_RSA::GetRandomBytesNeeded( unsigned int* BytesNeeded, UbiRandomState* Random )
{
    return Cipher->GetRandomBytesNeeded( BytesNeeded, Random );
}
