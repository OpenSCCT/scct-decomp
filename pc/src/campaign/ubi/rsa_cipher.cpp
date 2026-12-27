// rsa_cipher.cpp -- the RSA cipher of the ubi.com online library: keys, padding and the
// random bytes both need

#include "rsa.h"

#include <string.h>
#include "statics.h"
#include "crypto.h"

// PRNGModule_MGF1::PRNGModule_MGF1
PRNGModule_MGF1::PRNGModule_MGF1( HashAlgorithm::Kind HashKind )
    : PRNGAlgorithm( Mgf1 )
    , Counter( 0 )
    , Seed( 0 )
    , SeedSize( 0 )
    , Output( 0 )
    , OutputSize( 0 )
    , Next( 0 )
    , Left( 0 )
{
    switch ( HashKind ) {
    case HashAlgorithm::Md5:
        Hash = new HashModule_MD5;
        break;
    case HashAlgorithm::Sha1:
        Hash = new HashModule_SHA1;
        break;
    }
    OutputSize = Hash->GetDigestSize() * DigestsPerFill;
    Output = (unsigned char*)UbiAllocate( OutputSize );
}

// PRNGModule_MGF1::PRNGModule_MGF1: with a seed.
PRNGModule_MGF1::PRNGModule_MGF1( HashAlgorithm::Kind HashKind, const unsigned char* InSeed,
    unsigned int InSeedSize )
    : PRNGAlgorithm( Mgf1 )
    , Counter( 0 )
    , Seed( 0 )
    , SeedSize( 0 )
    , Output( 0 )
    , OutputSize( 0 )
    , Next( 0 )
    , Left( 0 )
{
    switch ( HashKind ) {
    case HashAlgorithm::Md5:
        Hash = new HashModule_MD5;
        break;
    case HashAlgorithm::Sha1:
        Hash = new HashModule_SHA1;
        break;
    }
    OutputSize = Hash->GetDigestSize() * DigestsPerFill;
    Output = (unsigned char*)UbiAllocate( OutputSize );
    SetSeed( InSeed, InSeedSize );
}

// PRNGModule_MGF1::~PRNGModule_MGF1
PRNGModule_MGF1::~PRNGModule_MGF1()
{
    if ( Hash != 0 ) {
        delete Hash;
        Hash = 0;
    }
    if ( Output != 0 ) {
        UbiRelease( Output );
        Output = 0;
    }
    if ( Seed != 0 ) {
        UbiRelease( Seed );
        Seed = 0;
    }
}

// PRNGModule_MGF1::SetSeed: the next byte asked for comes from the new seed.
void PRNGModule_MGF1::SetSeed( const unsigned char* InSeed, unsigned int InSeedSize )
{
    if ( Seed != 0 ) {
        UbiRelease( Seed );
        Seed = 0;
    }
    Seed = (unsigned char*)UbiAllocate( InSeedSize );
    memcpy( Seed, InSeed, InSeedSize );
    SeedSize = InSeedSize;
    Left = 0;
}

// PRNGModule_MGF1::GetBit: the parity of a random byte.
unsigned char PRNGModule_MGF1::GetBit()
{
    return UbiParity( GetByte() );
}

// PRNGModule_MGF1::GetByte
unsigned char PRNGModule_MGF1::GetByte()
{
    if ( Left == 0 ) {
        Fill();
    }
    Left--;
    return *Next++;
}

// PRNGModule_MGF1::GetBytes
void PRNGModule_MGF1::GetBytes( unsigned char* Bytes, unsigned int Size )
{
    unsigned char* Out = Bytes;
    unsigned int i;

    for ( i = 0; i < Size; i++ ) {
        *Out++ = GetByte();
    }
}

// PRNGModule_MGF1::GetRange: a number from Low to High, both included.
unsigned __int64 PRNGModule_MGF1::GetRange( unsigned __int64 High, unsigned __int64 Low )
{
    unsigned __int64 Range;
    unsigned __int64 Value;
    unsigned int Bytes;
    unsigned int Bits;

    if ( High == Low ) {
        return High;
    }
    Range = High - Low;
    Bytes = UbiByteCount( Range );
    Bits = UbiBitCount( Range );
    GetBytes( (unsigned char*)&Value, Bytes );
    Value = UbiLowBits( Value, Bits );
    while ( Value > Range ) {
        Value = UbiLowBits( ( Value << 8 ) | GetByte(), Bits );
    }
    return Value + Low;
}

// PRNGModule_MGF1::Fill: digests the seed followed by a counter until the output is full.
void PRNGModule_MGF1::Fill()
{
    unsigned int DigestSize = Hash->GetDigestSize();
    unsigned char* CounterBytes;
    unsigned char* Digest;
    unsigned char* Block;

    Next = Output;
    CounterBytes = (unsigned char*)UbiAllocate( CounterSize );
    Digest = (unsigned char*)UbiAllocate( DigestSize );
    Block = (unsigned char*)UbiAllocate( SeedSize + CounterSize );
    if ( SeedSize != 0 ) {
        memcpy( Block, Seed, SeedSize );
    }
    while ( Next < Output + OutputSize ) {
        UbiWriteBigEndian( Counter++, CounterBytes, CounterSize );
        memcpy( Block + SeedSize, CounterBytes, CounterSize );
        Hash->Update( Block, SeedSize + CounterSize );
        Hash->Final();
        Hash->GetDigest( Digest );
        Hash->Reset();
        memcpy( Next, Digest, DigestSize );
        Next += DigestSize;
    }
    UbiRelease( CounterBytes );
    UbiRelease( Digest );
    UbiRelease( Block );
    Next = Output;
    Left = OutputSize;
}

enum { SmallPrimeCount = 4 };

// RSA::RSA
RSA::RSA()
{
}

// RSA::GenerateKeys: makes a pair of keys from two random primes.
unsigned char RSA::GenerateKeys( UbiRsaPublicKey* PublicKey, UbiRsaPrivateKey* PrivateKey,
    UbiRsaKeyRequest* Request, UbiRandomState* Random )
{
    unsigned long D[RSA_MAX_DIGITS];
    unsigned long DP[RSA_MAX_DIGITS];
    unsigned long DQ[RSA_MAX_DIGITS];
    unsigned long E[RSA_MAX_DIGITS];
    unsigned long N[RSA_MAX_DIGITS];
    unsigned long P[RSA_MAX_DIGITS];
    unsigned long PhiN[RSA_MAX_DIGITS];
    unsigned long PMinus1[RSA_MAX_DIGITS];
    unsigned long Q[RSA_MAX_DIGITS];
    unsigned long QInverse[RSA_MAX_DIGITS];
    unsigned long QMinus1[RSA_MAX_DIGITS];
    unsigned long T[RSA_MAX_DIGITS];
    unsigned int NDigits;
    unsigned int PDigits;
    int Status;

    if ( Request->Bits < RSA_MIN_BITS || Request->Bits > RSA_MAX_BITS ) {
        return 0;
    }
    NDigits = ( Request->Bits + 31 ) / 32;
    PDigits = ( NDigits + 1 ) / 2;
    if ( ( Status = RandomNumber( P, PDigits, Random ) ) != 0
        || ( Status = RandomNumber( Q, PDigits, Random ) ) != 0 ) {
        return (unsigned char)Status;
    }
    Math.SetZero( E, NDigits );
    E[0] = Request->bLargeExponent ? 65537 : 3;
    FindPrime( P, ( Request->Bits + 1 ) / 2, P, PDigits, E, 1 );
    FindPrime( Q, Request->Bits / 2, Q, PDigits, E, 1 );
    if ( Math.Compare( P, Q, PDigits ) < 0 ) {
        Math.Copy( T, P, PDigits );
        Math.Copy( P, Q, PDigits );
        Math.Copy( Q, T, PDigits );
    }
    Math.Multiply( N, P, Q, PDigits );
    Math.InverseModulo( QInverse, Q, P, PDigits );
    Math.SetDigit( T, 1, NDigits );
    Math.Subtract( PMinus1, P, T, PDigits );
    Math.Subtract( QMinus1, Q, T, PDigits );
    Math.Multiply( PhiN, PMinus1, QMinus1, PDigits );
    Math.InverseModulo( D, E, PhiN, NDigits );
    Math.Modulo( DP, D, NDigits, PMinus1, PDigits );
    Math.Modulo( DQ, D, NDigits, QMinus1, PDigits );
    PublicKey->Bits = PrivateKey->Bits = Request->Bits;
    Math.ToBytes( PublicKey->Modulus, RSA_MAX_BYTES, N, NDigits );
    Math.ToBytes( PublicKey->Exponent, RSA_MAX_BYTES, E, 1 );
    memcpy( PrivateKey->Modulus, PublicKey->Modulus, RSA_MAX_BYTES );
    memcpy( PrivateKey->PublicExponent, PublicKey->Exponent, RSA_MAX_BYTES );
    Math.ToBytes( PrivateKey->Exponent, RSA_MAX_BYTES, D, NDigits );
    Math.ToBytes( PrivateKey->Prime[0], RSA_MAX_PRIME_BYTES, P, PDigits );
    Math.ToBytes( PrivateKey->Prime[1], RSA_MAX_PRIME_BYTES, Q, PDigits );
    Math.ToBytes( PrivateKey->PrimeExponent[0], RSA_MAX_PRIME_BYTES, DP, PDigits );
    Math.ToBytes( PrivateKey->PrimeExponent[1], RSA_MAX_PRIME_BYTES, DQ, PDigits );
    Math.ToBytes( PrivateKey->Coefficient, RSA_MAX_PRIME_BYTES, QInverse, PDigits );
    return 1;
}

// RSA::PublicEncrypt: fills the data up with random bytes and enciphers it with a public key.
bool RSA::PublicEncrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
    unsigned int* OutputSize, UbiRsaPublicKey* Key, UbiRandomState* Random )
{
    unsigned char Block[RSA_MAX_BYTES];
    unsigned char Byte;
    unsigned int BlockSize = ( Key->Bits + 7 ) / 8;
    unsigned int i;

    if ( Output == 0 || BlockSize != *OutputSize ) {
        *OutputSize = BlockSize;
        return false;
    }
    if ( Size + RSA_PADDING > BlockSize ) {
        return false;
    }
    Block[0] = 0;
    Block[1] = 2;
    for ( i = 2; i < BlockSize - Size - 1; i++ ) {
        do {
            RandomBytes( &Byte, 1, Random );
        } while ( Byte == 0 );
        Block[i] = Byte;
    }
    Block[i++] = 0;
    memcpy( &Block[i], Data, Size );
    return PublicBlock( Output, OutputSize, Block, BlockSize, Key );
}

// RSA::PrivateEncrypt: fills the data up and enciphers it with a private key.
bool RSA::PrivateEncrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
    unsigned int* OutputSize, UbiRsaPrivateKey* Key )
{
    unsigned char Block[RSA_MAX_BYTES];
    unsigned int BlockSize = ( Key->Bits + 7 ) / 8;
    unsigned int i;

    if ( Output == 0 || BlockSize != *OutputSize ) {
        *OutputSize = BlockSize;
        return false;
    }
    if ( Size + RSA_PADDING > BlockSize ) {
        return false;
    }
    Block[0] = 0;
    Block[1] = 1;
    for ( i = 2; i < BlockSize - Size - 1; i++ ) {
        Block[i] = 0xff;
    }
    Block[i++] = 0;
    memcpy( &Block[i], Data, Size );
    return PrivateBlock( Output, OutputSize, Block, BlockSize, Key );
}

// RSA::PublicDecrypt: undoes PrivateEncrypt.
bool RSA::PublicDecrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
    unsigned int* OutputSize, UbiRsaPublicKey* Key )
{
    unsigned char Block[RSA_MAX_BYTES];
    unsigned int PlainSize;
    unsigned int BlockSize = ( Key->Bits + 7 ) / 8;
    unsigned int i;

    if ( Output == 0 || BlockSize != *OutputSize ) {
        *OutputSize = BlockSize;
        return false;
    }
    if ( Size > BlockSize ) {
        return false;
    }
    if ( !PublicBlock( Block, &PlainSize, Data, Size, Key ) ) {
        return false;
    }
    if ( PlainSize != BlockSize ) {
        return false;
    }
    if ( Block[0] != 0 || Block[1] != 1 ) {
        return false;
    }
    for ( i = 2; i < BlockSize - 1; i++ ) {
        if ( Block[i] != 0xff ) {
            break;
        }
    }
    if ( Block[i++] != 0 ) {
        return false;
    }
    *OutputSize = BlockSize - i;
    if ( *OutputSize + RSA_PADDING > BlockSize ) {
        return false;
    }
    memcpy( Output, &Block[i], *OutputSize );
    return true;
}

// RSA::PrivateDecrypt: undoes PublicEncrypt.
bool RSA::PrivateDecrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
    unsigned int* OutputSize, UbiRsaPrivateKey* Key )
{
    unsigned char Block[RSA_MAX_BYTES];
    unsigned int PlainSize;
    unsigned int BlockSize = ( Key->Bits + 7 ) / 8;
    unsigned int i;

    if ( Output == 0 || BlockSize != *OutputSize ) {
        *OutputSize = BlockSize;
        return false;
    }
    if ( Size > BlockSize ) {
        return false;
    }
    if ( !PrivateBlock( Block, &PlainSize, Data, Size, Key ) ) {
        return false;
    }
    if ( PlainSize != BlockSize ) {
        return false;
    }
    if ( Block[0] != 0 || Block[1] != 2 ) {
        return false;
    }
    for ( i = 2; i < BlockSize - 1; i++ ) {
        if ( Block[i] == 0 ) {
            break;
        }
    }
    i++;
    if ( i >= BlockSize ) {
        return false;
    }
    *OutputSize = BlockSize - i;
    if ( *OutputSize + RSA_PADDING > BlockSize ) {
        return false;
    }
    memcpy( Output, &Block[i], *OutputSize );
    return true;
}

// RSA::RandomNumber: a random number of the given length.
int RSA::RandomNumber( unsigned long* Output, unsigned int Digits, UbiRandomState* Random )
{
    unsigned char Bytes[RSA_MAX_BYTES];
    int Status;

    if ( ( Status = RandomBytes( Bytes, Digits * 4, Random ) ) != 0 ) {
        return Status;
    }
    Math.FromBytes( Output, Digits, Bytes, Digits * 4 );
    return 0;
}

// RSA::FindPrime: brings a number into the range of the given length and steps through the odd
// numbers after it until one is a prime that suits the exponent.
void RSA::FindPrime( unsigned long* Output, unsigned int Bits, const unsigned long* Start,
    unsigned int Digits, const unsigned long* Exponent, unsigned int ExponentDigits )
{
    unsigned long Candidate[RSA_MAX_DIGITS];
    unsigned long Range[RSA_MAX_DIGITS];
    unsigned long Limit[RSA_MAX_DIGITS];
    unsigned long Step[RSA_MAX_DIGITS];

    Math.SetPowerOfTwo( Range, Bits - 2, Digits );
    Math.SetPowerOfTwo( Limit, Bits - 1, Digits );
    Math.Add( Limit, Limit, Range, Digits );
    Math.Modulo( Candidate, Start, Digits, Range, Digits );
    Math.Add( Candidate, Candidate, Limit, Digits );
    if ( Math.IsEven( Candidate, Digits ) ) {
        Math.SetDigit( Step, 1, Digits );
        Math.Add( Candidate, Candidate, Step, Digits );
    }
    Math.SetDigit( Step, 2, Digits );
    Math.Subtract( Limit, Limit, Step, Digits );
    Math.Add( Limit, Limit, Range, Digits );
    while ( !IsUsablePrime( Candidate, Digits, Exponent, ExponentDigits ) ) {
        if ( Math.Compare( Candidate, Limit, Digits ) > 0 ) {
            Math.Subtract( Candidate, Candidate, Range, Digits );
        }
        Math.Add( Candidate, Candidate, Step, Digits );
    }
    Math.Copy( Output, Candidate, Digits );
}

// RSA::IsUsablePrime: a probable prime whose predecessor shares no factor with the exponent.
int RSA::IsUsablePrime( const unsigned long* Number, unsigned int Digits,
    const unsigned long* Exponent, unsigned int ExponentDigits )
{
    unsigned long One[RSA_MAX_DIGITS];
    unsigned long Predecessor[RSA_MAX_DIGITS];

    Math.SetDigit( One, 1, Digits );
    Math.Subtract( Predecessor, Number, One, Digits );
    return IsProbablePrime( Number, Digits )
        && IsRelativelyPrime( Predecessor, Digits, Exponent, ExponentDigits );
}

// RSA::IsProbablePrime
int RSA::IsProbablePrime( const unsigned long* Number, unsigned int Digits )
{
    return !HasSmallFactor( Number, Digits ) && PassesFermatTest( Number, Digits );
}

// RSA::HasSmallFactor
int RSA::HasSmallFactor( const unsigned long* Number, unsigned int Digits )
{
    unsigned long Rest[1];
    unsigned int i;

    for ( i = 0; i < SmallPrimeCount; i++ ) {
        Math.SetZero( Rest, 1 );
        Rest[0] = GUbiSmallPrimes[i];
        Math.Modulo( Rest, Number, Digits, Rest, 1 );
        if ( Math.IsZero( Rest, 1 ) ) {
            return 1;
        }
    }
    return 0;
}

// RSA::PassesFermatTest: whether two to the power of the number leaves two.
int RSA::PassesFermatTest( const unsigned long* Number, unsigned int Digits )
{
    unsigned long Two[RSA_MAX_DIGITS];
    unsigned long Power[RSA_MAX_DIGITS];

    Math.SetDigit( Two, 2, Digits );
    Math.PowerModulo( Power, Two, Number, Digits, Number, Digits );
    return Math.IsEqual( Two, Power, Digits );
}

// RSA::IsRelativelyPrime
int RSA::IsRelativelyPrime( const unsigned long* A, unsigned int ADigits,
    const unsigned long* B, unsigned int BDigits )
{
    unsigned long Divisor[RSA_MAX_DIGITS];
    unsigned long One[RSA_MAX_DIGITS];

    Math.SetZero( Divisor, ADigits );
    Math.Copy( Divisor, B, BDigits );
    Math.GreatestCommonDivisor( Divisor, A, Divisor, ADigits );
    Math.SetDigit( One, 1, ADigits );
    return Math.IsEqual( Divisor, One, ADigits );
}

// RSA::InitRandom
int RSA::InitRandom( UbiRandomState* Random )
{
    Random->BytesNeeded = 256;
    memset( Random->State, 0, sizeof( Random->State ) );
    Random->OutputAvailable = 0;
    return 0;
}

// RSA::ClearRandom
int RSA::ClearRandom( UbiRandomState* Random )
{
    memset( Random, 0, sizeof( *Random ) );
    return 0;
}

// RSA::RandomBytes: digests the state again and again, counting it up after each digest.
int RSA::RandomBytes( unsigned char* Output, unsigned int Size, UbiRandomState* Random )
{
    MD5 Hash;
    unsigned int Available;
    unsigned int i;

    if ( Random->BytesNeeded != 0 ) {
        return 1;
    }
    Available = Random->OutputAvailable;
    while ( Size > Available ) {
        memcpy( Output, &Random->Output[16 - Available], Available );
        Output += Available;
        Size -= Available;
        Hash.Update( Random->State, 16 );
        Hash.Final( Random->Output );
        Available = 16;
        for ( i = 0; i < 16; i++ ) {
            if ( Random->State[15 - i]++ ) {
                break;
            }
        }
    }
    memcpy( Output, &Random->Output[16 - Available], Size );
    Random->OutputAvailable = Available - Size;
    return 0;
}

// RSA::GetRandomBytesNeeded
int RSA::GetRandomBytesNeeded( unsigned int* BytesNeeded, UbiRandomState* Random )
{
    *BytesNeeded = Random->BytesNeeded;
    return 0;
}

// RSA::AddRandom: adds the digest of some random data to the state.
int RSA::AddRandom( UbiRandomState* Random, const unsigned char* Data, unsigned int Size )
{
    MD5 Hash;
    unsigned char Digest[MD5::DigestSize];
    unsigned int i;
    unsigned int Sum;

    Hash.Update( Data, Size );
    Hash.Final( Digest );
    Sum = 0;
    for ( i = 0; i < 16; i++ ) {
        Sum += Random->State[15 - i] + Digest[15 - i];
        Random->State[15 - i] = (unsigned char)Sum;
        Sum >>= 8;
    }
    if ( Random->BytesNeeded < Size ) {
        Random->BytesNeeded = 0;
    } else {
        Random->BytesNeeded -= Size;
    }
    memset( Digest, 0, sizeof( Digest ) );
    return 0;
}

// RSA::PublicBlock: raises a block to the public exponent.
bool RSA::PublicBlock( unsigned char* Output, unsigned int* OutputSize,
    const unsigned char* Input, unsigned int InputSize, UbiRsaPublicKey* Key )
{
    unsigned long C[RSA_MAX_DIGITS];
    unsigned long E[RSA_MAX_DIGITS];
    unsigned long M[RSA_MAX_DIGITS];
    unsigned long N[RSA_MAX_DIGITS];
    unsigned int EDigits;
    unsigned int NDigits;

    Math.FromBytes( M, RSA_MAX_DIGITS, Input, InputSize );
    Math.FromBytes( N, RSA_MAX_DIGITS, Key->Modulus, RSA_MAX_BYTES );
    Math.FromBytes( E, RSA_MAX_DIGITS, Key->Exponent, RSA_MAX_BYTES );
    NDigits = Math.CountDigits( N, RSA_MAX_DIGITS );
    EDigits = Math.CountDigits( E, RSA_MAX_DIGITS );
    if ( Math.Compare( M, N, NDigits ) >= 0 ) {
        return false;
    }
    Math.PowerModulo( C, M, E, EDigits, N, NDigits );
    *OutputSize = ( Key->Bits + 7 ) / 8;
    Math.ToBytes( Output, *OutputSize, C, NDigits );
    return true;
}

// RSA::PrivateBlock: raises a block to the private exponent, modulo each of the two primes, and
// puts the two results together.
bool RSA::PrivateBlock( unsigned char* Output, unsigned int* OutputSize,
    const unsigned char* Input, unsigned int InputSize, UbiRsaPrivateKey* Key )
{
    unsigned long C[RSA_MAX_DIGITS];
    unsigned long CP[RSA_MAX_DIGITS];
    unsigned long CQ[RSA_MAX_DIGITS];
    unsigned long DP[RSA_MAX_DIGITS];
    unsigned long DQ[RSA_MAX_DIGITS];
    unsigned long MP[RSA_MAX_DIGITS];
    unsigned long MQ[RSA_MAX_DIGITS];
    unsigned long N[RSA_MAX_DIGITS];
    unsigned long P[RSA_MAX_DIGITS];
    unsigned long Q[RSA_MAX_DIGITS];
    unsigned long QInverse[RSA_MAX_DIGITS];
    unsigned long T[RSA_MAX_DIGITS];
    unsigned int CDigits;
    unsigned int NDigits;
    unsigned int PDigits;

    Math.FromBytes( C, RSA_MAX_DIGITS, Input, InputSize );
    Math.FromBytes( N, RSA_MAX_DIGITS, Key->Modulus, RSA_MAX_BYTES );
    Math.FromBytes( P, RSA_MAX_DIGITS, Key->Prime[0], RSA_MAX_PRIME_BYTES );
    Math.FromBytes( Q, RSA_MAX_DIGITS, Key->Prime[1], RSA_MAX_PRIME_BYTES );
    Math.FromBytes( DP, RSA_MAX_DIGITS, Key->PrimeExponent[0], RSA_MAX_PRIME_BYTES );
    Math.FromBytes( DQ, RSA_MAX_DIGITS, Key->PrimeExponent[1], RSA_MAX_PRIME_BYTES );
    Math.FromBytes( QInverse, RSA_MAX_DIGITS, Key->Coefficient, RSA_MAX_PRIME_BYTES );
    CDigits = Math.CountDigits( C, RSA_MAX_DIGITS );
    NDigits = Math.CountDigits( N, RSA_MAX_DIGITS );
    PDigits = Math.CountDigits( P, RSA_MAX_DIGITS );
    if ( Math.Compare( C, N, NDigits ) >= 0 ) {
        return false;
    }
    Math.Modulo( CP, C, CDigits, P, PDigits );
    Math.Modulo( CQ, C, CDigits, Q, PDigits );
    Math.PowerModulo( MP, CP, DP, PDigits, P, PDigits );
    Math.SetZero( MQ, NDigits );
    Math.PowerModulo( MQ, CQ, DQ, PDigits, Q, PDigits );
    if ( Math.Compare( MP, MQ, PDigits ) >= 0 ) {
        Math.Subtract( T, MP, MQ, PDigits );
    } else {
        Math.Subtract( T, MQ, MP, PDigits );
        Math.Subtract( T, P, T, PDigits );
    }
    Math.MultiplyModulo( T, T, QInverse, P, PDigits );
    Math.Multiply( T, T, Q, PDigits );
    Math.Add( T, T, MQ, NDigits );
    *OutputSize = ( Key->Bits + 7 ) / 8;
    Math.ToBytes( Output, *OutputSize, T, NDigits );
    return true;
}
