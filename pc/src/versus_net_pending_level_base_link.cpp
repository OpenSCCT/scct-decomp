// versus_net_pending_level_base_link.cpp -- the base of a pending level, linked in as context
//
// Never a unit of its own.
#include "versus_net_pending_level.h"

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.Add(1, sizeof(T));
    return (T *)Array.Data + Index;
}

// TArray<FString>::TArray, 0xc550
template <class T> __declspec(noinline) TArray<T>::TArray(const TArray &Other)
    : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(((T *)Other.Data)[i]);
}

// FURL::FURL, 0xca9b0
__declspec(noinline) FURL::FURL(const FURL &Other)
    : Protocol(Other.Protocol), Host(Other.Host), Port(Other.Port), Map(Other.Map), Op(Other.Op),
      Portal(Other.Portal), Valid(Other.Valid)
{
}

// FAKEMATCH: ULevelBase::ULevelBase, 0xf4e30, without the twelve lists of actors.
__declspec(noinline) ULevelBase::ULevelBase(UEngine *InEngine, const FURL &InURL)
    : Engine(InEngine), URL(InURL)
{
}

// Scaffolding for the link, not part of a unit.
void Escape(void *);
void Driver_NetPendingLevelBase(const FURL &Source)
{
    FURL Copy(Source);
    Escape(&Copy);
}
