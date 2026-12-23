// versus_in_bunch_link.cpp -- copying an incoming bunch, linked in as context
//
// Never a unit of its own. The bodies are retail's, and retail calls each out of line: FInBunch at 0xdfee0, FBitReader at 0xdff30,
// FArchive at 0xe0020 and TArray<BYTE> at 0xe1a90.
#include "versus_in_bunch.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

// FArray::FArray, inlined below
inline FArray::FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
{
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
}

// TArray<T>::TArray
template <class T> __declspec(noinline) TArray<T>::TArray(const TArray &Other)
    : FArray(Other.ArrayNum, sizeof(T))
{
    appMemcpy(Data, Other.Data, ArrayNum * sizeof(T));
}

// FArchive::FArchive
__declspec(noinline) FArchive::FArchive(const FArchive &Other)
    : ArVer(Other.ArVer), ArNetVer(Other.ArNetVer), ArLicenseeVer(Other.ArLicenseeVer),
      ArIsLoading(Other.ArIsLoading), ArIsSaving(Other.ArIsSaving), ArIsTrans(Other.ArIsTrans),
      ArIsPersistent(Other.ArIsPersistent), ArForEdit(Other.ArForEdit),
      ArForClient(Other.ArForClient), ArForServer(Other.ArForServer), ArIsError(Other.ArIsError),
      ArIsCriticalError(Other.ArIsCriticalError), unk_34(Other.unk_34), MaxTextLength(Other.MaxTextLength),
      Limit(Other.Limit)
{
}

// FBitReader::FBitReader
__declspec(noinline) FBitReader::FBitReader(const FBitReader &Other)
    : FArchive(Other), Buffer(Other.Buffer), Num(Other.Num), Pos(Other.Pos)
{
}

// FInBunch::FInBunch
__declspec(noinline) FInBunch::FInBunch(const FInBunch &Other)
    : FBitReader(Other), Next(Other.Next), Connection(Other.Connection), ChIndex(Other.ChIndex),
      ChType(Other.ChType), ChSequence(Other.ChSequence), PacketId(Other.PacketId),
      bOpen(Other.bOpen), bClose(Other.bClose), bReliable(Other.bReliable)
{
}
