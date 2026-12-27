// blowfish.cpp -- the Blowfish block cipher of the ubi.com online library

#include "crypto.h"

#include <string.h>
#include "statics.h"
#include <math.h>

// CipherModule_Blowfish::CipherModule_Blowfish
CipherModule_Blowfish::CipherModule_Blowfish()
    : CryptoAlgorithm( Blowfish )
{
    Cipher = new CBlowFish;
}

// CipherModule_Blowfish::CipherModule_Blowfish: with a key.
CipherModule_Blowfish::CipherModule_Blowfish( const unsigned char* Key, unsigned int Length )
    : CryptoAlgorithm( Blowfish )
{
    Cipher = new CBlowFish;
    Cipher->SetKey( Key, Length );
}

// CipherModule_Blowfish::~CipherModule_Blowfish
CipherModule_Blowfish::~CipherModule_Blowfish()
{
    if ( Cipher != 0 ) {
        delete Cipher;
    }
    Cipher = 0;
}

// CipherModule_Blowfish::SetKey
bool CipherModule_Blowfish::SetKey( const unsigned char* Key, unsigned int Length )
{
    Cipher->SetKey( Key, Length );
    return true;
}

// CipherModule_Blowfish::Reset
void CipherModule_Blowfish::Reset()
{
    Cipher->Clear();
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

// CipherModule_Blowfish::Test
bool CipherModule_Blowfish::Test()
{
    return Cipher->Test();
}

// CipherModule_GSXor::CipherModule_GSXor
CipherModule_GSXor::CipherModule_GSXor()
    : CryptoAlgorithm( GSXor )
{
    Cipher = new CGSXor;
}

// CipherModule_GSXor::CipherModule_GSXor: this cipher has no key.
CipherModule_GSXor::CipherModule_GSXor( const unsigned char* Key, unsigned int Length )
    : CryptoAlgorithm( GSXor )
{
    Cipher = new CGSXor;
}

// CipherModule_GSXor::~CipherModule_GSXor
CipherModule_GSXor::~CipherModule_GSXor()
{
    if ( Cipher != 0 ) {
        delete Cipher;
    }
    Cipher = 0;
}

// CipherModule_GSXor::SetKey: the scrambling has no key.
bool CipherModule_GSXor::SetKey( const unsigned char* Key, unsigned int Length )
{
    return true;
}

// CipherModule_GSXor::Reset
void CipherModule_GSXor::Reset()
{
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

// CipherModule_GSXor::Test
bool CipherModule_GSXor::Test()
{
    return Cipher->Test();
}

// The digits of pi the cipher starts from.

// CBlowFish::CBlowFish: keeps a copy of the first subkeys and boxes.
CBlowFish::CBlowFish()
{
    int i;
    int j;

    for ( i = 0; i < Rounds + 2; i++ ) {
        InitialP[i] = GUbiBlowfishP[i];
    }
    for ( i = 0; i < SBoxes; i++ ) {
        for ( j = 0; j < SBoxSize; j++ ) {
            InitialS[i][j] = GUbiBlowfishS[i][j];
        }
    }
}

// CBlowFish::~CBlowFish: forgets the key.
CBlowFish::~CBlowFish()
{
    Clear();
}

// CBlowFish::Clear
void CBlowFish::Clear()
{
    memset( P, 0, sizeof( P ) + sizeof( S ) );
}

// CBlowFish::Round: the round function.
unsigned long CBlowFish::Round( unsigned long Value )
{
    unsigned short D = (unsigned short)( Value & 0xff );
    Value >>= 8;
    unsigned short C = (unsigned short)( Value & 0xff );
    Value >>= 8;
    unsigned short B = (unsigned short)( Value & 0xff );
    Value >>= 8;
    unsigned short A = (unsigned short)( Value & 0xff );
    unsigned long Mixed = S[0][A] + S[1][B];

    Mixed = Mixed ^ S[2][C];
    Mixed = Mixed + S[3][D];
    return Mixed;
}

// CBlowFish::EncryptBlock: enciphers one block of two words.
void CBlowFish::EncryptBlock( unsigned long* Left, unsigned long* Right )
{
    unsigned long L = *Left;
    unsigned long R = *Right;
    unsigned long Swap;
    int i;

    for ( i = 0; i < Rounds; i++ ) {
        L = L ^ P[i];
        R = Round( L ) ^ R;
        Swap = L;
        L = R;
        R = Swap;
    }
    Swap = L;
    L = R;
    R = Swap;
    R = R ^ P[Rounds];
    L = L ^ P[Rounds + 1];
    *Left = L;
    *Right = R;
}

// CBlowFish::DecryptBlock: deciphers one block of two words.
void CBlowFish::DecryptBlock( unsigned long* Left, unsigned long* Right )
{
    unsigned long L = *Left;
    unsigned long R = *Right;
    unsigned long Swap;
    int i;

    for ( i = Rounds + 1; i > 1; i-- ) {
        L = L ^ P[i];
        R = Round( L ) ^ R;
        Swap = L;
        L = R;
        R = Swap;
    }
    Swap = L;
    L = R;
    R = Swap;
    R = R ^ P[1];
    L = L ^ P[0];
    *Left = L;
    *Right = R;
}

// CBlowFish::Test: enciphers and deciphers one block with a known key and compares the results.
bool CBlowFish::Test()
{
    unsigned long Left = 1;
    unsigned long Right = 2;

    SetKey( (const unsigned char*)"TESTKEY", 7 );
    EncryptBlock( &Left, &Right );
    if ( Left != 0xdf333fd2 || Right != 0x30a71bb4 ) {
        return false;
    }
    DecryptBlock( &Left, &Right );
    if ( Left == 1 && Right == 2 ) {
        return true;
    }
    return false;
}

// CBlowFish::SetKey: expands a key into the subkeys and the boxes.
void CBlowFish::SetKey( const unsigned char* Key, unsigned int Length )
{
    int i;
    int j;
    int k;
    unsigned long Data;
    unsigned long L;
    unsigned long R;

    for ( i = 0; i < SBoxes; i++ ) {
        for ( j = 0; j < SBoxSize; j++ ) {
            S[i][j] = InitialS[i][j];
        }
    }
    j = 0;
    for ( i = 0; i < Rounds + 2; i++ ) {
        Data = 0;
        for ( k = 0; k < 4; k++ ) {
            Data = ( Data << 8 ) | Key[j];
            j = j + 1;
            if ( j >= Length ) {
                j = 0;
            }
        }
        P[i] = InitialP[i] ^ Data;
    }
    L = 0;
    R = 0;
    for ( i = 0; i < Rounds + 2; i += 2 ) {
        EncryptBlock( &L, &R );
        P[i] = L;
        P[i + 1] = R;
    }
    for ( i = 0; i < SBoxes; i++ ) {
        for ( j = 0; j < SBoxSize; j += 2 ) {
            EncryptBlock( &L, &R );
            S[i][j] = L;
            S[i][j + 1] = R;
        }
    }
}

// CGSXor::Encrypt: inverts the bytes, writes them along the diagonals of a square and reads
// the square back row by row.
void CGSXor::Encrypt( unsigned char* Data, int Size )
{
    int Side;
    int Cells;
    short* Grid;
    int i;
    int j;
    int Row;
    int Column;
    int Written;

    Invert( Data, Size );
    Side = (int)sqrt( (double)Size );
    if ( Side * Side < Size ) {
        Side++;
    }
    Cells = Side * Side;
    Grid = (short*)UbiAllocate( Cells * sizeof( short ) );
    memset( Grid, 0xff, Cells * sizeof( short ) );
    Row = 0;
    Column = 0;
    for ( i = 0; i < Size; i++ ) {
        if ( Column >= Side ) {
            Column = Row + 2;
            Row = Side - 1;
        } else if ( Row < 0 ) {
            Row = Column;
            Column = 0;
        }
        Grid[Row * Side + Column] = Data[i];
        Row--;
        Column++;
    }
    Written = 0;
    for ( i = 0; i < Side; i++ ) {
        for ( j = 0; j < Side; j++ ) {
            if ( Grid[i * Side + j] != -1 ) {
                Data[Written] = (unsigned char)Grid[i * Side + j];
                Written++;
            }
        }
    }
    UbiRelease( Grid );
}

// CGSXor::Decrypt: undoes Encrypt.
void CGSXor::Decrypt( unsigned char* Data, int Size )
{
    double Root;
    int Side;
    unsigned char* Grid;
    int i;
    int Row;
    int Column;

    Root = sqrt( (double)Size );
    Side = (int)Root;
    if ( Side < Root ) {
        Side++;
    }
    Grid = (unsigned char*)UbiAllocate( Side * Side );
    memset( Grid, 0, Side * Side );
    Row = 0;
    Column = 0;
    for ( i = 0; i < Size; i++ ) {
        if ( Column >= Side ) {
            Column = Row + 2;
            Row = Side - 1;
        } else if ( Row < 0 ) {
            Row = Column;
            Column = 0;
        }
        Grid[Row * Side + Column] = 1;
        Row--;
        Column++;
    }
    Row = 0;
    Column = 0;
    i = 0;
    while ( i < Size ) {
        if ( Column >= Side ) {
            Row++;
            Column = 0;
        }
        if ( Grid[Row * Side + Column] != 0 ) {
            Grid[Row * Side + Column] = Data[i];
            i++;
        }
        Column++;
    }
    Row = 0;
    Column = 0;
    for ( i = 0; i < Size; i++ ) {
        if ( Column >= Side ) {
            Column = Row + 2;
            Row = Side - 1;
        } else if ( Row < 0 ) {
            Row = Column;
            Column = 0;
        }
        Data[i] = Grid[Row * Side + Column];
        Row--;
        Column++;
    }
    Invert( Data, Size );
    UbiRelease( Grid );
}

// CGSXor::Test: always good.
bool CGSXor::Test()
{
    return true;
}

// CGSXor::Invert: exclusive-ors every byte with a number that goes up from byte to byte.
void CGSXor::Invert( unsigned char* Data, int Size )
{
    int i;

    for ( i = 0; i < Size; i++ ) {
        Data[i] ^= (unsigned char)( i - 0x77 );
    }
}
