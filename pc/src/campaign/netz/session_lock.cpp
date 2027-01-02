// session_lock.cpp -- the lock of the session and the memory of the network library
#include "session_object_views.h"

// Keeps the two functions of the header that the program calls as well: LockListeners (0x5b710) and
// UnlockListeners (0x5b740).
void (*const GListenerLockFunctions[])() = {LockListeners, UnlockListeners};

// NetZMalloc (0x5b7a0): gives the network library a block. Its text names UnNetZ::Malloc.
void *NetZMalloc(DWORD Size)
{
    GNetZBlocks++;
    return GMalloc->Malloc(Size, L"UnNetZ::Malloc");
}

// NetZFree (0x5b7c0): takes a block of the network library back. The name is invented.
void NetZFree(void *Block)
{
    GNetZBlocks--;
    GMalloc->Free(Block);
}
