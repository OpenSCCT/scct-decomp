// versus_ubi_simple_message.h -- the short enciphered messages of the ubi.com online library
//
// clSimpleMessage and clCDKeyMessage are named by the type information of the image. The names
// of their members are invented after what they do.

#ifndef VERSUS_UBI_SIMPLE_MESSAGE_H
#define VERSUS_UBI_SIMPLE_MESSAGE_H

#include "versus_ubi_crypto.h"

// clDataList: a list of data, which can be written as bytes and read back.
class clDataList {
public:
    bool Serialize( char* Target, unsigned* Size ) const;
    bool Deserialize( const char* Source, unsigned Size );
};

// clSimpleMessage: a list of data behind a type and a size, enciphered as a whole.
class clSimpleMessage : public clExtalloc_Override_Baseclass {
public:
    clSimpleMessage( unsigned char InType, CryptoAlgorithm* InCipher, const clDataList* Values );
    clSimpleMessage( unsigned char InType, CryptoAlgorithm* InCipher, const char* Bytes,
        unsigned BytesSize );
    virtual ~clSimpleMessage();

    bool Write( char* Target, unsigned* TargetSize );
    bool Read( clDataList* Values );

private:
    // The type, one byte, and the size of what follows, in the byte order of the network.
    enum { HeaderSize = 5 };

    unsigned char Type;
    CryptoAlgorithm* Cipher;
    char* Data;
    unsigned Size;
};

// clCDKeyMessage: a message to or from the server of the CD keys.
class clCDKeyMessage : public clSimpleMessage {
public:
    clCDKeyMessage( const clDataList* Values );
    clCDKeyMessage( const char* Bytes, unsigned BytesSize );
    virtual ~clCDKeyMessage();

private:
    enum { MessageType = 0xd3 };

    static CryptoAlgorithm* __stdcall GetCipher();
};

#endif
