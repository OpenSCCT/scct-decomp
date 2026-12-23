// versus_ubi_cipher_modules.cpp -- the two ciphers of the ubi.com online library behind their
// common interface
#include "versus_ubi_crypto.h"

#include <string.h>

// CipherModule_Blowfish::CipherModule_Blowfish
CipherModule_Blowfish::CipherModule_Blowfish( const unsigned char* Key, unsigned int Length )
    : CryptoAlgorithm( Blowfish )
{
    Cipher = new CBlowFish;
    Cipher->SetKey( Key, Length );
}

// CipherModule_Blowfish::Encrypt: enciphers a copy of the data, filled up with zeroes to whole
// blocks, and writes the size of the data after it. Without enough room it only tells the size.
bool CipherModule_Blowfish::Encrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize )
{
    unsigned int Rest;
    unsigned int PaddedSize;
    unsigned char* Buffer;
    unsigned char* Start;
    unsigned int i;

    if ( Size > MaxSize ) {
        *OutputSize = 0;
        return false;
    }
    Rest = Size % BlockSize;
    if ( Rest == 0 ) {
        Rest = BlockSize;
    }
    PaddedSize = Size - Rest + BlockSize;
    if ( Output != 0 && *OutputSize >= PaddedSize + sizeof( unsigned short ) ) {
        Buffer = (unsigned char*)UbiAllocate( PaddedSize );
        memset( Buffer, 0, PaddedSize );
        Start = Buffer;
        memcpy( Buffer, Data, Size );
        for ( i = 0; i < PaddedSize; i += BlockSize ) {
            Cipher->EncryptBlock( (unsigned long*)Buffer, (unsigned long*)( Buffer + 4 ) );
            Buffer += BlockSize;
        }
        *OutputSize = PaddedSize + sizeof( unsigned short );
        memcpy( Output, Start, PaddedSize );
        *(unsigned short*)( Output + PaddedSize ) = (unsigned short)Size;
        UbiRelease( Start );
        return true;
    }
    *OutputSize = PaddedSize + sizeof( unsigned short );
    return false;
}

// CipherModule_Blowfish::Decrypt: undoes Encrypt.
bool CipherModule_Blowfish::Decrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize )
{
    unsigned short DataSize;
    unsigned int Rest;
    unsigned int PaddedSize;
    unsigned char* Buffer;
    unsigned char* Start;
    unsigned int i;

    DataSize = *(const unsigned short*)( Data + Size - sizeof( unsigned short ) );
    if ( Output != 0 && *OutputSize >= DataSize ) {
        Rest = ( Size - sizeof( unsigned short ) ) % BlockSize;
        if ( Rest == 0 ) {
            Rest = BlockSize;
        }
        PaddedSize = Size - sizeof( unsigned short ) - Rest + BlockSize;
        Buffer = (unsigned char*)UbiAllocate( PaddedSize );
        memset( Buffer, 0, PaddedSize );
        Start = Buffer;
        memcpy( Buffer, Data, PaddedSize );
        for ( i = 0; i < PaddedSize; i += BlockSize ) {
            Cipher->DecryptBlock( (unsigned long*)Buffer, (unsigned long*)( Buffer + 4 ) );
            Buffer += BlockSize;
        }
        *OutputSize = DataSize;
        memcpy( Output, Start, DataSize );
        UbiRelease( Start );
        return true;
    }
    *OutputSize = DataSize;
    return false;
}

// CipherModule_GSXor::CipherModule_GSXor: this cipher has no key.
CipherModule_GSXor::CipherModule_GSXor( const unsigned char* Key, unsigned int Length )
    : CryptoAlgorithm( GSXor )
{
    Cipher = new CGSXor;
}

// CipherModule_GSXor::SetKey: the scrambling has no key.
bool CipherModule_GSXor::SetKey( const unsigned char* Key, unsigned int Length )
{
    return true;
}

// CipherModule_GSXor::Encrypt: the output has to have exactly the size of the data.
bool CipherModule_GSXor::Encrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize )
{
    if ( Output == 0 || *OutputSize != Size ) {
        *OutputSize = Size;
        return false;
    }
    memcpy( Output, Data, *OutputSize );
    Cipher->Encrypt( Output, *OutputSize );
    return true;
}

// CipherModule_GSXor::Decrypt
bool CipherModule_GSXor::Decrypt( const unsigned char* Data, unsigned int Size,
    unsigned char* Output, unsigned int* OutputSize )
{
    if ( Output == 0 || *OutputSize != Size ) {
        *OutputSize = Size;
        return false;
    }
    memcpy( Output, Data, *OutputSize );
    Cipher->Decrypt( Output, *OutputSize );
    return true;
}
