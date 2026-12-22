// versus_ubi_cd_key_cipher.cpp -- the cipher of the ubi.com library's CD key messages

#include <stdlib.h>
#include <string.h>

#include "versus_ubi_simple_message.h"

#define CD_KEY_MESSAGE_KEY "SKJDHF$0maoijfn4i8$aJdnv1jaldifar93-AS_dfo;hjhC4jhflasnF3fnd"

// The cipher, whether it was made, and the function that takes it down when the program ends.
extern CipherModule_Blowfish GCdKeyCipher;
extern unsigned char GCdKeyCipherMade;
extern "C" void __cdecl DestroyCdKeyCipher();

// FAKEMATCH: the original is a function-local static CipherModule_Blowfish( Key, strlen( Key ) ).
// The byte gate cannot bind the private function the compiler makes to take such an object down. The file is built without /GX
// because a new expression, unlike a static, would add an exception frame.
// clCDKeyMessage::GetCipher: the cipher all CD key messages share.
CryptoAlgorithm* __stdcall clCDKeyMessage::GetCipher()
{
    if ( !( GCdKeyCipherMade & 1 ) ) {
        GCdKeyCipherMade |= 1;
        ::new ( &GCdKeyCipher ) CipherModule_Blowfish( (const unsigned char*)CD_KEY_MESSAGE_KEY,
            (unsigned short)strlen( CD_KEY_MESSAGE_KEY ) );
        atexit( DestroyCdKeyCipher );
    }
    return &GCdKeyCipher;
}
