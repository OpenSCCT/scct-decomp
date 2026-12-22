// versus_ubi_hash_modules.cpp -- the two digests of the ubi.com online library behind their
// common interface
#include "versus_ubi_crypto.h"

#include <string.h>

// HashModule_SHA1::HashModule_SHA1
HashModule_SHA1::HashModule_SHA1()
    : HashAlgorithm( Sha1 )
{
    bFinal = false;
    Hash = new SecureHashAlgorithm1;
    memset( Digest, 0, sizeof( Digest ) );
}

// HashModule_SHA1::~HashModule_SHA1
HashModule_SHA1::~HashModule_SHA1()
{
    delete Hash;
    memset( Digest, 0, sizeof( Digest ) );
}

// HashModule_SHA1::Reset
void HashModule_SHA1::Reset()
{
    Hash->Init();
    bFinal = false;
    memset( Digest, 0, sizeof( Digest ) );
}

// HashModule_SHA1::Update
bool HashModule_SHA1::Update( const unsigned char* Data, unsigned int Size )
{
    if ( bFinal ) {
        return false;
    }
    Hash->Update( Data, Size );
    return true;
}

// HashModule_SHA1::Final
bool HashModule_SHA1::Final()
{
    if ( bFinal ) {
        return false;
    }
    Hash->Final( Digest );
    bFinal = true;
    return true;
}

// HashModule_SHA1::GetDigestText: writes the digest in hexadecimal.
bool HashModule_SHA1::GetDigestText( char* Output )
{
    int i;

    if ( !bFinal ) {
        return false;
    }
    for ( i = 0; i < SecureHashAlgorithm1::DigestSize; i++ ) {
        sprintf( Output + i * 2, "%02x", Digest[i] );
    }
    return true;
}

// HashModule_MD5::HashModule_MD5
HashModule_MD5::HashModule_MD5()
    : HashAlgorithm( Md5 )
{
    bFinal = false;
    Hash = new MD5;
    memset( Digest, 0, sizeof( Digest ) );
}

// HashModule_MD5::~HashModule_MD5
HashModule_MD5::~HashModule_MD5()
{
    delete Hash;
    memset( Digest, 0, sizeof( Digest ) );
}

// HashModule_MD5::Reset
void HashModule_MD5::Reset()
{
    Hash->Init();
    bFinal = false;
    memset( Digest, 0, sizeof( Digest ) );
}

// HashModule_MD5::Update
bool HashModule_MD5::Update( const unsigned char* Data, unsigned int Size )
{
    if ( bFinal ) {
        return false;
    }
    Hash->Update( Data, Size );
    return true;
}

// HashModule_MD5::UpdateFromFile: adds the rest of a file.
bool HashModule_MD5::UpdateFromFile( FILE* File )
{
    unsigned char Buffer[1024];
    unsigned int Size;

    while ( ( Size = fread( Buffer, 1, sizeof( Buffer ), File ) ) != 0 ) {
        Hash->Update( Buffer, Size );
    }
    return true;
}

// HashModule_MD5::Final
bool HashModule_MD5::Final()
{
    if ( bFinal ) {
        return false;
    }
    Hash->Final( Digest );
    bFinal = true;
    return true;
}

// HashModule_MD5::GetDigestText: writes the digest in hexadecimal.
bool HashModule_MD5::GetDigestText( char* Output )
{
    int i;

    if ( !bFinal ) {
        return false;
    }
    for ( i = 0; i < MD5::DigestSize; i++ ) {
        sprintf( Output + i * 2, "%02x", Digest[i] );
    }
    return true;
}
