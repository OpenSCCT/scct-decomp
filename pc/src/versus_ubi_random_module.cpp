// versus_ubi_random_module.cpp -- the random number generator of the ubi.com online library:
// the mask generation function MGF1 over one of the library's digests
#include "versus_ubi_crypto.h"

#include <string.h>

// PRNGModule_MGF1::PRNGModule_MGF1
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
