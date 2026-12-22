// versus_ubi_simple_message.cpp -- the short enciphered messages of the ubi.com online library

#include <string.h>

#include "versus_ubi_simple_message.h"

extern "C" __declspec( dllimport ) unsigned long __stdcall ntohl( unsigned long Value );
extern "C" __declspec( dllimport ) unsigned long __stdcall htonl( unsigned long Value );

// clSimpleMessage::clSimpleMessage: enciphers a list of data.
clSimpleMessage::clSimpleMessage( unsigned char InType, CryptoAlgorithm* InCipher,
    const clDataList* Values )
    : Type( InType )
    , Cipher( InCipher )
    , Data( 0 )
    , Size( 0 )
{
    if ( Values != 0 ) {
        unsigned PlainSize = 0;

        Values->Serialize( 0, &PlainSize );

        char* Plain = (char*)UbiAllocate( PlainSize );

        if ( Values->Serialize( Plain, &PlainSize ) == true && InCipher != 0 ) {
            InCipher->Encrypt( (unsigned char*)Plain, PlainSize, 0, &Size );
            Data = (char*)UbiAllocate( Size );
            if ( !InCipher->Encrypt( (unsigned char*)Plain, PlainSize, (unsigned char*)Data,
                     &Size ) ) {
                UbiRelease( Data );
                Data = 0;
                Size = 0;
            }
        }
        UbiRelease( Plain );
    }
}

// clSimpleMessage::clSimpleMessage: keeps what came from the network.
clSimpleMessage::clSimpleMessage( unsigned char InType, CryptoAlgorithm* InCipher,
    const char* Bytes, unsigned BytesSize )
    : Type( InType )
    , Cipher( InCipher )
    , Data( 0 )
    , Size( 0 )
{
    if ( Bytes != 0 && BytesSize > HeaderSize ) {
        unsigned char BytesType = Bytes[0];
        unsigned long DataSize;

        memcpy( &DataSize, Bytes + 1, sizeof( DataSize ) );
        DataSize = ntohl( DataSize );
        if ( BytesSize - HeaderSize == DataSize && Type == BytesType ) {
            Size = DataSize;
            Data = (char*)UbiAllocate( Size );
            memcpy( Data, Bytes + HeaderSize, Size );
        }
    }
}

// clSimpleMessage::Write: writes the message for the network. Gives only the size, and false,
// when there is no room for it.
bool clSimpleMessage::Write( char* Target, unsigned* TargetSize )
{
    if ( TargetSize == 0 ) {
        return false;
    }
    if ( Data == 0 ) {
        *TargetSize = 0;
        return false;
    }
    if ( Target != 0 && *TargetSize >= Size + HeaderSize ) {
        *Target = Type;
        *(unsigned long*)( Target + 1 ) = htonl( Size );
        memcpy( Target + HeaderSize, Data, Size );
        *TargetSize = Size + HeaderSize;
        return true;
    }
    *TargetSize = Size + HeaderSize;
    return false;
}

// clSimpleMessage::Read: deciphers the message into a list of data.
bool clSimpleMessage::Read( clDataList* Values )
{
    bool bResult = false;

    if ( Values == 0 ) {
        return false;
    }
    if ( Data == 0 ) {
        return false;
    }
    if ( Cipher != 0 ) {
        unsigned PlainSize = 0;

        Cipher->Decrypt( (unsigned char*)Data, Size, 0, &PlainSize );

        char* Plain = (char*)UbiAllocate( PlainSize );

        if ( Cipher->Decrypt( (unsigned char*)Data, Size, (unsigned char*)Plain, &PlainSize )
            == true ) {
            bResult = Values->Deserialize( Plain, PlainSize );
        }
        UbiRelease( Plain );
    } else {
        bResult = Values->Deserialize( Data, Size );
    }
    return bResult;
}

// clCDKeyMessage::GetCipher: the cipher all CD key messages share.
CryptoAlgorithm* __stdcall clCDKeyMessage::GetCipher()
{
    static const char Key[] = "SKJDHF$0maoijfn4i8$aJdnv1jaldifar93-AS_dfo;hjhC4jhflasnF3fnd";
    static CipherModule_Blowfish Cipher(
        (const unsigned char*)Key, (unsigned short)strlen( Key ) );

    return &Cipher;
}

// clCDKeyMessage::clCDKeyMessage: makes a request.
clCDKeyMessage::clCDKeyMessage( const clDataList* Values )
    : clSimpleMessage( MessageType, GetCipher(), Values )
{
}

// clCDKeyMessage::clCDKeyMessage: takes an answer.
clCDKeyMessage::clCDKeyMessage( const char* Bytes, unsigned BytesSize )
    : clSimpleMessage( MessageType, GetCipher(), Bytes, BytesSize )
{
}
