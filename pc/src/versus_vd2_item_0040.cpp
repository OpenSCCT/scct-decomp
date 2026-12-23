// Work item 0040: a compressed-buffer reader archive (RVA 0x9be0-0x9dcf).
// Base class is FArchive (ArVer 0xaf = 175, ArNetVer 2000). The derived
// class name is not recovered: FArchiveCompressedReader_9be0 is neutral.
// It owns an inner archive, reads two sizes from it, reads the compressed
// payload and inflates it with zlib's uncompress (FUN_10b21b94).

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_core_archive.h"

extern "C" int uncompress( BYTE* Dest, DWORD* DestLen, const BYTE* Source, DWORD SourceLen );

// Allocation tag shared by both buffers (retail 0x10c109d8).
extern const TCHAR FArchiveCompressedReader_Tag[];

class FArchiveCompressedReader_9be0 : public FArchive
{
public:
	__forceinline FArchiveCompressedReader_9be0( FArchive* InInner )
	:	Inner( InInner )
	,	Pos( 0 )
	,	BufferBase( 0 )
	,	Size( 0 )
	{
		ArIsLoading = ArIsPersistent = 1;
		DWORD Sizes[2];
		Inner->Serialize( Sizes, sizeof(Sizes) );
		Buffer = (BYTE*)GMalloc->Malloc( Sizes[0], FArchiveCompressedReader_Tag );
		BYTE* Compressed = (BYTE*)GMalloc->Malloc( Sizes[1], FArchiveCompressedReader_Tag );
		Inner->Serialize( Compressed, Sizes[1] );
		DWORD DestLen = Sizes[0];
		uncompress( Buffer, &DestLen, Compressed, Sizes[1] );
		Size = Sizes[0];
		Total = Sizes[0];
		BufferBase = 0;
		GMalloc->Free( Compressed );
	}
	__forceinline ~FArchiveCompressedReader_9be0()
	{
		CloseInner();
		GMalloc->Free( Buffer );
		Pos = BufferBase = Size = 0;
	}
	void CloseInner()
	{
		if( Inner )
		{
			Inner->Close();
			delete Inner;
			Inner = 0;
		}
	}
	UBOOL Close();

	FArchive* Inner;
	INT Pos;
	INT BufferBase;
	INT Size;
	INT Total;
	BYTE* Buffer;
};

// RVA 0x9da0
UBOOL FArchiveCompressedReader_9be0::Close()
{
	CloseInner();
	return !ArIsError;
}

// RVA 0x9be0: the constructor. Retail passes the object on the stack and the
// inner archive in ECX (a link-time-generated convention); __fastcall with an
// unused EDX argument reproduces it.
FArchiveCompressedReader_9be0* __fastcall FArchiveCompressedReader_9be0_Construct( FArchive* InInner, INT Unused, FArchiveCompressedReader_9be0* Mem )
{
	Mem->FArchiveCompressedReader_9be0::FArchiveCompressedReader_9be0( InInner );
	return Mem;
}

// RVA 0x9d00: the destructor, with the object passed on the stack.
void __stdcall FArchiveCompressedReader_9be0_Destroy( FArchiveCompressedReader_9be0* Self )
{
	Self->~FArchiveCompressedReader_9be0();
}
