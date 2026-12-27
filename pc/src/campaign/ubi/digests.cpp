// digests.cpp -- the two digests of the ubi.com online library behind their
// common interface

#include "crypto.h"

#include <string.h>
#include "secure_hash_algorithm_1.h"

// HashModule_SHA1::HashModule_SHA1
HashModule_SHA1::HashModule_SHA1()
    : HashAlgorithm( Sha1 )
{
    bFinal = false;
    Hash = new SecureHashAlgorithm1;
    memset( Digest, 0, sizeof( Digest ) );
}

// HashModule_SHA1::HashModule_SHA1: the digest of the rest of a file.
HashModule_SHA1::HashModule_SHA1( FILE* File )
    : HashAlgorithm( Sha1 )
{
    unsigned char Buffer[0x400];
    unsigned int Length;

    Hash = new SecureHashAlgorithm1;
    memset( Digest, 0, sizeof( Digest ) );
    while ( ( Length = fread( Buffer, 1, sizeof( Buffer ), File ) ) != 0 ) {
        Hash->Update( Buffer, Length );
    }
    Hash->Final( Digest );
    bFinal = true;
}

// HashModule_SHA1::HashModule_SHA1: the digest of some bytes.
HashModule_SHA1::HashModule_SHA1( const unsigned char* Data, unsigned int Size )
    : HashAlgorithm( Sha1 )
{
    Hash = new SecureHashAlgorithm1;
    memset( Digest, 0, sizeof( Digest ) );
    Hash->Update( Data, Size );
    Hash->Final( Digest );
    bFinal = true;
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

// HashModule_SHA1::UpdateFromFile: puts the rest of a file into the digest.
bool HashModule_SHA1::UpdateFromFile( FILE* File )
{
    unsigned char Buffer[0x400];
    unsigned int Length;

    while ( ( Length = fread( Buffer, 1, sizeof( Buffer ), File ) ) != 0 ) {
        Hash->Update( Buffer, Length );
    }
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

// HashModule_SHA1::GetDigest: false while the digest is not ended.
bool HashModule_SHA1::GetDigest( unsigned char* Output )
{
    if ( !bFinal ) {
        return false;
    }
    memcpy( Output, Digest, sizeof( Digest ) );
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

// HashModule_MD5::HashModule_MD5: the digest of the rest of a file.
HashModule_MD5::HashModule_MD5( FILE* File )
    : HashAlgorithm( Md5 )
{
    unsigned char Buffer[0x400];
    unsigned int Length;

    Hash = new MD5;
    memset( Digest, 0, sizeof( Digest ) );
    while ( ( Length = fread( Buffer, 1, sizeof( Buffer ), File ) ) != 0 ) {
        Hash->Update( Buffer, Length );
    }
    Hash->Final( Digest );
    bFinal = true;
}

// HashModule_MD5::HashModule_MD5: the digest of some bytes.
HashModule_MD5::HashModule_MD5( const unsigned char* Data, unsigned int Size )
    : HashAlgorithm( Md5 )
{
    Hash = new MD5;
    memset( Digest, 0, sizeof( Digest ) );
    Hash->Update( Data, Size );
    Hash->Final( Digest );
    bFinal = true;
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

// HashModule_MD5::GetDigest: false while the digest is not ended.
bool HashModule_MD5::GetDigest( unsigned char* Output )
{
    if ( !bFinal ) {
        return false;
    }
    memcpy( Output, Digest, sizeof( Digest ) );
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

extern "C" void *__cdecl memcpy(void *, const void *, unsigned int);
extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memcpy, memset)

void SecureHashAlgorithm1::Init()
{
    memset(&Context, 0, sizeof(Context));
    Context.State[0] = 0x67452301;
    Context.State[1] = 0xefcdab89;
    Context.State[2] = 0x98badcfe;
    Context.State[3] = 0x10325476;
    Context.State[4] = 0xc3d2e1f0;
    Context.Count[0] = Context.Count[1] = 0;
}

void SecureHashAlgorithm1::Update(const unsigned char *Input, unsigned long Length)
{
    unsigned long Bits = Context.Count[0];
    if ((Context.Count[0] = Bits + (Length << 3)) < Bits)
        ++Context.Count[1];
    Context.Count[1] += Length >> 29;

    unsigned long Used = (Bits >> 3) & (BlockSize - 1);
    if (Used) {
        unsigned long Free = BlockSize - Used;
        unsigned char *Tail = Context.Buffer.Bytes + Used;
        if (Length < Free) {
            memcpy(Tail, Input, Length);
            return;
        }
        memcpy(Tail, Input, Free);
        ByteReverse(Context.Buffer.Words, BlockSize);
        Transform(Context.State, Context.Buffer.Words);
        Input += Free;
        Length -= Free;
    }

    while (Length >= BlockSize) {
        memcpy(Context.Buffer.Bytes, Input, BlockSize);
        ByteReverse(Context.Buffer.Words, BlockSize);
        Transform(Context.State, Context.Buffer.Words);
        Input += BlockSize;
        Length -= BlockSize;
    }
    memcpy(Context.Buffer.Bytes, Input, Length);
}

void SecureHashAlgorithm1::Final(unsigned char *Digest)
{
    int Used = ((int)Context.Count[0] >> 3) & (BlockSize - 1);
    unsigned char *Tail = Context.Buffer.Bytes + Used;
    *Tail++ = 0x80;

    int Free = BlockSize - 1 - Used;
    if (Free < 8) {
        memset(Tail, 0, Free);
        ByteReverse(Context.Buffer.Words, BlockSize);
        Transform(Context.State, Context.Buffer.Words);
        memset(Context.Buffer.Bytes, 0, BlockSize - 8);
    } else {
        memset(Tail, 0, Free - 8);
    }
    Context.Buffer.Words[14] = Context.Count[1];
    Context.Buffer.Words[15] = Context.Count[0];
    ByteReverse(Context.Buffer.Words, BlockSize - 8);
    Transform(Context.State, Context.Buffer.Words);
    CopyDigest(Digest, Context.State, DigestSize);
    memset(&Context, 0, sizeof(Context));
}

void SecureHashAlgorithm1::ByteReverse(unsigned long *Data, unsigned long Length)
{
    for (unsigned long Words = Length / sizeof(unsigned long); Words; --Words) {
        unsigned long Word = *Data;
        Word = ((Word & 0xff00ff00) >> 8) | ((Word & 0x00ff00ff) << 8);
        *Data++ = (Word >> 16) | (Word << 16);
    }
}

void SecureHashAlgorithm1::CopyDigest(unsigned char *Output, const unsigned long *Words,
    unsigned long Length)
{
    for (unsigned long Word = 0, Byte = 0; Byte < Length; ++Word, Byte += 4) {
        Output[Byte + 3] = (unsigned char)(Words[Word] & 0xff);
        Output[Byte + 2] = (unsigned char)((Words[Word] >> 8) & 0xff);
        Output[Byte + 1] = (unsigned char)((Words[Word] >> 16) & 0xff);
        Output[Byte] = (unsigned char)((Words[Word] >> 24) & 0xff);
    }
}

static inline unsigned long RotateLeft(unsigned long Value, unsigned Count)
{
    return (Value << Count) | (Value >> (32 - Count));
}

static inline unsigned long Choose(unsigned long B, unsigned long C, unsigned long D)
{
    return (B & (C ^ D)) ^ D;
}

static inline unsigned long Parity(unsigned long B, unsigned long C, unsigned long D)
{
    return B ^ C ^ D;
}

static inline unsigned long Majority(unsigned long B, unsigned long C, unsigned long D)
{
    return (B & C) | ((B | C) & D);
}

#define SHA1_ROUND(Mix, Constant, A, B, C, D, E, Word) \
    do { \
        (E) += RotateLeft((A), 5) + Mix((B), (C), (D)) + (Word) + (Constant); \
        (B) = RotateLeft((B), 30); \
    } while (0)

#define INPUT_ROUND(Mix, K, A, B, C, D, E, I) \
    do { \
        Words[I] = Data[I]; \
        SHA1_ROUND(Mix, K, A, B, C, D, E, Words[I]); \
    } while (0)

// Sixteen words hold the rolling SHA-1 schedule. Each expansion replaces the oldest word.
#define EXPANDED_ROUND(Mix, K, A, B, C, D, E, I, Expanded) \
    do { \
        Expanded = Words[((I) - 3) & 15] ^ Words[((I) - 8) & 15] ^ \
                   Words[((I) - 14) & 15] ^ Words[(I) & 15]; \
        Words[(I) & 15] = RotateLeft(Expanded, 1); \
        SHA1_ROUND(Mix, K, A, B, C, D, E, Words[(I) & 15]); \
    } while (0)

void SecureHashAlgorithm1::Transform(unsigned long *State, const unsigned long *Data)
{
    unsigned long A = State[0];
    unsigned long B = State[1];
    unsigned long C = State[2];
    unsigned long D = State[3];
    unsigned long E = State[4];

    Block Schedule;
    unsigned long *Words = Schedule.Words;
    unsigned long Expanded;

    const unsigned long ChooseConstant = 0x5a827999;
    const unsigned long ParityConstant = 0x6ed9eba1;
    const unsigned long MajorityConstant = 0x8f1bbcdc;
    const unsigned long FinalConstant = 0xca62c1d6;

    INPUT_ROUND(Choose, ChooseConstant, A, B, C, D, E, 0);
    INPUT_ROUND(Choose, ChooseConstant, E, A, B, C, D, 1);
    INPUT_ROUND(Choose, ChooseConstant, D, E, A, B, C, 2);
    INPUT_ROUND(Choose, ChooseConstant, C, D, E, A, B, 3);
    INPUT_ROUND(Choose, ChooseConstant, B, C, D, E, A, 4);
    INPUT_ROUND(Choose, ChooseConstant, A, B, C, D, E, 5);
    INPUT_ROUND(Choose, ChooseConstant, E, A, B, C, D, 6);
    INPUT_ROUND(Choose, ChooseConstant, D, E, A, B, C, 7);
    INPUT_ROUND(Choose, ChooseConstant, C, D, E, A, B, 8);
    INPUT_ROUND(Choose, ChooseConstant, B, C, D, E, A, 9);
    INPUT_ROUND(Choose, ChooseConstant, A, B, C, D, E, 10);
    INPUT_ROUND(Choose, ChooseConstant, E, A, B, C, D, 11);
    INPUT_ROUND(Choose, ChooseConstant, D, E, A, B, C, 12);
    INPUT_ROUND(Choose, ChooseConstant, C, D, E, A, B, 13);
    INPUT_ROUND(Choose, ChooseConstant, B, C, D, E, A, 14);
    INPUT_ROUND(Choose, ChooseConstant, A, B, C, D, E, 15);
    EXPANDED_ROUND(Choose, ChooseConstant, E, A, B, C, D, 16, Expanded);
    EXPANDED_ROUND(Choose, ChooseConstant, D, E, A, B, C, 17, Expanded);
    EXPANDED_ROUND(Choose, ChooseConstant, C, D, E, A, B, 18, Expanded);
    EXPANDED_ROUND(Choose, ChooseConstant, B, C, D, E, A, 19, Expanded);

    EXPANDED_ROUND(Parity, ParityConstant, A, B, C, D, E, 20, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, E, A, B, C, D, 21, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, D, E, A, B, C, 22, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, C, D, E, A, B, 23, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, B, C, D, E, A, 24, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, A, B, C, D, E, 25, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, E, A, B, C, D, 26, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, D, E, A, B, C, 27, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, C, D, E, A, B, 28, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, B, C, D, E, A, 29, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, A, B, C, D, E, 30, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, E, A, B, C, D, 31, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, D, E, A, B, C, 32, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, C, D, E, A, B, 33, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, B, C, D, E, A, 34, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, A, B, C, D, E, 35, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, E, A, B, C, D, 36, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, D, E, A, B, C, 37, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, C, D, E, A, B, 38, Expanded);
    EXPANDED_ROUND(Parity, ParityConstant, B, C, D, E, A, 39, Expanded);

    EXPANDED_ROUND(Majority, MajorityConstant, A, B, C, D, E, 40, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, E, A, B, C, D, 41, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, D, E, A, B, C, 42, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, C, D, E, A, B, 43, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, B, C, D, E, A, 44, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, A, B, C, D, E, 45, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, E, A, B, C, D, 46, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, D, E, A, B, C, 47, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, C, D, E, A, B, 48, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, B, C, D, E, A, 49, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, A, B, C, D, E, 50, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, E, A, B, C, D, 51, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, D, E, A, B, C, 52, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, C, D, E, A, B, 53, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, B, C, D, E, A, 54, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, A, B, C, D, E, 55, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, E, A, B, C, D, 56, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, D, E, A, B, C, 57, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, C, D, E, A, B, 58, Expanded);
    EXPANDED_ROUND(Majority, MajorityConstant, B, C, D, E, A, 59, Expanded);

    EXPANDED_ROUND(Parity, FinalConstant, A, B, C, D, E, 60, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, E, A, B, C, D, 61, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, D, E, A, B, C, 62, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, C, D, E, A, B, 63, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, B, C, D, E, A, 64, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, A, B, C, D, E, 65, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, E, A, B, C, D, 66, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, D, E, A, B, C, 67, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, C, D, E, A, B, 68, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, B, C, D, E, A, 69, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, A, B, C, D, E, 70, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, E, A, B, C, D, 71, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, D, E, A, B, C, 72, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, C, D, E, A, B, 73, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, B, C, D, E, A, 74, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, A, B, C, D, E, 75, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, E, A, B, C, D, 76, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, D, E, A, B, C, 77, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, C, D, E, A, B, 78, Expanded);
    EXPANDED_ROUND(Parity, FinalConstant, B, C, D, E, A, 79, Expanded);

    State[0] += A;
    State[1] += B;
    State[2] += C;
    State[3] += D;
    State[4] += E;
}
