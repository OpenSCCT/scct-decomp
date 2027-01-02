// shared_directories.cpp -- the list of the stream files that maps share, as the texture streamer saves them
#include "texture_stream_views.h"

// The removal of characters, without the loop over destructors that characters do not have.
// VIEW: part of TArray, to be joined with containers.h
template<> inline void TArray<TCHAR>::Remove(INT Index, INT Count)
{
    TArrayStorage<TCHAR>::Remove(Index, Count, sizeof(TCHAR));
}

// TArray<FSharedDirectory>::Remove (0x1b1840): takes directories out of the list and destroys them
template void TArray<FSharedDirectory>::Remove(INT Index, INT Count);
