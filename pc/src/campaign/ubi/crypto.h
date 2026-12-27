// crypto.h -- the ciphers, digests and generators of the ubi.com online library
//
// The class names and the bases come from the run-time type information of the image. The names
// of the members and of the functions are invented; the offsets are the binary's.

#ifndef CAMPAIGN_UBI_CRYPTO_H
#define CAMPAIGN_UBI_CRYPTO_H

#include <stdio.h>

#include "cl_extalloc.h"
#include "md5.h"
#include "secure_hash_algorithm_1.h"
#include "stl.h"

// CBlowFish: the Blowfish block cipher.
class CBlowFish : public clExtalloc_Override_Baseclass {
public:
    enum { Rounds = 16, SBoxes = 4, SBoxSize = 256 };

    CBlowFish();
    virtual ~CBlowFish();
    void Clear();
    unsigned long Round( unsigned long Value );
    void EncryptBlock( unsigned long* Left, unsigned long* Right );
    void DecryptBlock( unsigned long* Left, unsigned long* Right );
    void SetKey( const unsigned char* Key, unsigned int Length );
    bool Test();

private:
    unsigned long P[Rounds + 2];
    unsigned long S[SBoxes][SBoxSize];
    unsigned long InitialP[Rounds + 2];
    unsigned long InitialS[SBoxes][SBoxSize];
};

// CGSXor: the library's own scrambling of short texts.
class CGSXor : public clExtalloc_Override_Baseclass {
public:
    CGSXor()
    {
    }

    void Encrypt( unsigned char* Data, int Size );
    void Decrypt( unsigned char* Data, int Size );
    bool Test();
    void Invert( unsigned char* Data, int Size );
};

// CryptoAlgorithm: a cipher behind a common interface.
class CryptoAlgorithm : public clExtalloc_Override_Baseclass {
public:
    enum Kind { Blowfish, GSXor };

    CryptoAlgorithm( Kind InKind )
        : Type( InKind )
    {
    }

    virtual bool SetKey( const unsigned char* Key, unsigned int Length ) = 0;
    virtual void Reset() = 0;
    virtual bool Encrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize ) = 0;
    virtual bool Decrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize ) = 0;
    virtual bool Test() = 0;

    Kind Type;
};

class CipherModule_Blowfish : public CryptoAlgorithm {
public:
    CipherModule_Blowfish();
    CipherModule_Blowfish( const unsigned char* Key, unsigned int Length );
    virtual ~CipherModule_Blowfish();
    virtual bool SetKey( const unsigned char* Key, unsigned int Length );
    virtual void Reset();
    virtual bool Encrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize );
    virtual bool Decrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize );
    virtual bool Test();

private:
    enum { BlockSize = 8, MaxSize = 0xffff };

    CBlowFish* Cipher;
};

class CipherModule_GSXor : public CryptoAlgorithm {
public:
    CipherModule_GSXor();
    CipherModule_GSXor( const unsigned char* Key, unsigned int Length );
    virtual ~CipherModule_GSXor();
    virtual bool SetKey( const unsigned char* Key, unsigned int Length );
    virtual void Reset();
    virtual bool Encrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize );
    virtual bool Decrypt( const unsigned char* Data, unsigned int Size, unsigned char* Output,
        unsigned int* OutputSize );
    virtual bool Test();

private:
    CGSXor* Cipher;
};

// HashAlgorithm: a digest behind a common interface.
class HashAlgorithm : public clExtalloc_Override_Baseclass {
public:
    enum Kind { Md5, Sha1 };

    HashAlgorithm( Kind InKind )
        : Type( InKind )
    {
    }

    virtual void Reset() = 0;
    virtual bool UpdateFromFile( FILE* File ) = 0;
    virtual bool Update( const unsigned char* Data, unsigned int Size ) = 0;
    virtual bool Final() = 0;
    virtual bool GetDigest( unsigned char* Output ) = 0;
    virtual bool GetDigestText( char* Output ) = 0;
    virtual unsigned int GetDigestSize() = 0;
    virtual unsigned int GetDigestTextSize() = 0;

    bool bFinal;
    Kind Type;
};

class HashModule_SHA1 : public HashAlgorithm {
public:
    HashModule_SHA1();
    HashModule_SHA1( FILE* File );
    HashModule_SHA1( const unsigned char* Data, unsigned int Size );
    virtual ~HashModule_SHA1();
    virtual void Reset();
    virtual bool UpdateFromFile( FILE* File );
    virtual bool Update( const unsigned char* Data, unsigned int Size );
    virtual bool Final();
    virtual bool GetDigest( unsigned char* Output );
    virtual bool GetDigestText( char* Output );
    virtual unsigned int GetDigestSize();
    virtual unsigned int GetDigestTextSize();

private:
    unsigned char Digest[SecureHashAlgorithm1::DigestSize];
    SecureHashAlgorithm1* Hash;
};

class HashModule_MD5 : public HashAlgorithm {
public:
    HashModule_MD5();
    HashModule_MD5( FILE* File );
    HashModule_MD5( const unsigned char* Data, unsigned int Size );
    virtual ~HashModule_MD5();
    virtual void Reset();
    virtual bool UpdateFromFile( FILE* File );
    virtual bool Update( const unsigned char* Data, unsigned int Size );
    virtual bool Final();
    virtual bool GetDigest( unsigned char* Output );
    virtual bool GetDigestText( char* Output );
    virtual unsigned int GetDigestSize();
    virtual unsigned int GetDigestTextSize();

private:
    unsigned char Digest[MD5::DigestSize];
    MD5* Hash;
};

// PRNGAlgorithm: a generator of random bytes behind a common interface.
class PRNGAlgorithm : public clExtalloc_Override_Baseclass {
public:
    enum Kind { Mgf1 };

    PRNGAlgorithm( Kind InKind )
        : Type( InKind )
    {
    }

    virtual unsigned char GetBit() = 0;
    virtual unsigned char GetByte() = 0;
    virtual void GetBytes( unsigned char* Output, unsigned int Size ) = 0;
    virtual unsigned __int64 GetRange( unsigned __int64 High, unsigned __int64 Low ) = 0;

    Kind Type;
};

// PRNGModule_MGF1: random bytes from the mask generation function MGF1 over a digest.
class PRNGModule_MGF1 : public PRNGAlgorithm {
public:
    PRNGModule_MGF1( HashAlgorithm::Kind HashKind );
    PRNGModule_MGF1( HashAlgorithm::Kind HashKind, const unsigned char* Seed,
        unsigned int SeedSize );
    virtual ~PRNGModule_MGF1();
    virtual unsigned char GetBit();
    virtual unsigned char GetByte();
    virtual void GetBytes( unsigned char* Output, unsigned int Size );
    virtual unsigned __int64 GetRange( unsigned __int64 High, unsigned __int64 Low );
    void SetSeed( const unsigned char* Seed, unsigned int SeedSize );

private:
    enum { DigestsPerFill = 500, CounterSize = 4 };

    void Fill();

    HashAlgorithm* Hash;
    unsigned int Counter;
    unsigned char* Seed;
    unsigned int SeedSize;
    unsigned char* Output;
    unsigned int OutputSize;
    unsigned char* Next;
    unsigned int Left;
};

// Number helpers shared by the generators.
int __stdcall UbiParity( unsigned __int64 Value );
unsigned int __stdcall UbiByteCount( unsigned __int64 Value );
unsigned int __stdcall UbiBitCount( unsigned __int64 Value );
unsigned __int64 __stdcall UbiLowBits( unsigned __int64 Value, unsigned int Bits );
void __stdcall UbiWriteBigEndian( unsigned __int64 Value, unsigned char* Output,
    unsigned int Size );

#endif
