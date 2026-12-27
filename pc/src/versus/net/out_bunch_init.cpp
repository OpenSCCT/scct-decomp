// out_bunch_init.cpp -- FOutBunch::Init and FBitWriter::Reset (Versus 0x14a5e0, 0x14a6f0).
// Both expand the Win32 appMemzero of core/app_memzero.h, which retail wrote in assembly.

#include "../build.h"
#include "../../unreal_types.h"

enum { MAX_BUNCH_OVERHEAD_BITS = 0x51 };
enum { RELIABLE_BUFFER = 128 };

void *appMemcpy(void *Dest, const void *Src, INT Count);

#include "../core/app_memzero.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_add.h"
#include "../core/array_free.h"
#include "../core/array_clear.h"
#include "../core/array_new.h"
#include "channels.h"

// The bytes are copied as one block.
template <> inline TArray<BYTE> &TArray<BYTE>::operator=(const TArray<BYTE> &Other)
{
    if (this != &Other) {
        FArray::Empty(sizeof(BYTE), Other.ArrayNum);
        appMemcpy(Data, Other.Data, sizeof(BYTE) * Other.ArrayNum);
        ArrayNum = Other.ArrayNum;
    }
    return *this;
}

class FName;
class UClass;
class FLazyLoader;

class UPackageMap : public UObject
{
public:
    virtual UBOOL CanSerializeObject(UObject *Obj);
    virtual UBOOL SerializeObject(FArchive &Ar, UClass *Class, UObject *&Obj);
    virtual UBOOL SerializeName(FArchive &Ar, FName &Name);
};

// FBitWriter::Reset -- reallocates the buffer for InMaxBits bits and clears it.
void FBitWriter::Reset(INT InMaxBits)
{
    Max = (_WORD)InMaxBits;
    Buffer = TArray<BYTE>((InMaxBits + 7) / 8);
    Reset();
}

// FOutBunch::Init -- empties a bunch and binds it to a channel, growing the buffer when needed.
void FOutBunch::Init(UChannel *InChannel, BYTE bInClose, BYTE bInReliable)
{
    INT MaxBits = InChannel->Connection->MaxPacket - MAX_BUNCH_OVERHEAD_BITS;
    if (Max < MaxBits)
    {
        Reset(MaxBits);
    }
    else
    {
        Reset();
    }
    Channel = InChannel;
    ChIndex = InChannel->ChIndex;
    ChType = InChannel->ChType;
    bOpen = 0;
    bClose = bInClose;
    bReliable = bInReliable;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_14a5e0(FOutBunch *B, UChannel *C, BYTE bClose, BYTE bReliable)
{
    B->Init(C, bClose, bReliable);
}

void Driver_14a6f0(FBitWriter *W, INT MaxBits)
{
    Escape(&GMalloc);
    W->Reset(MaxBits);
}
