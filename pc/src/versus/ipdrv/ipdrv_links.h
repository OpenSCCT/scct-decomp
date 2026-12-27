// ipdrv_links.h -- what the sources of the socket owning script classes share
#ifndef VERSUS_IPDRV_IPDRV_LINKS_H
#define VERSUS_IPDRV_IPDRV_LINKS_H

#include "ipdrv_sockets.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "internet_links.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

inline void *operator new(unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}

inline void operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}

const ULONG INADDR_NONE = 0xffffffff;

void appMemcpy(void *Dest, const void *Src, INT Count);

inline void FD_ZERO(fd_set *Set) { Set->fd_count = 0; }
inline void FD_SET(SOCKET Socket, fd_set *Set)
{
    if (Set->fd_count < 64)
        Set->fd_array[Set->fd_count++] = Socket;
}

// An array out parameter: only a variable that is an array can be passed for one.
#define P_GET_ARRAY_REF(Type, Var) Type Var##T[255]; \
    GPropAddr = 0; Stack.Step(Stack.Object, Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : Var##T

#define P_GET_STR_REF(Var) FString Var##T; P_GET_REF(FString, Var)

#endif // VERSUS_IPDRV_IPDRV_LINKS_H
