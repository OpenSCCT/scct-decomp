// versus_linker_constructors.cpp -- constructing the part that both package linkers share
#include "versus_linker_tables.h"

// ULinker::ULinker: Success holds a marker until the linker is ready, and the context flags say
// which objects this program loads.
ULinker::ULinker(UObject *InRoot, const TCHAR *InFilename)
    : LinkerRoot(InRoot), Success(123456), Filename(InFilename), ContextFlags(0)
{
    if (GIsClient)
        ContextFlags |= RF_LoadForClient;
    if (GIsServer)
        ContextFlags |= RF_LoadForServer;
}

// Scaffolding for the link, not part of the unit.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }

void Driver_LinkerConstructors(void *Memory, UObject *Root, const TCHAR *Filename)
{
    new((EInternal *)Memory) ULinker(Root, Filename);
    new((EInternal *)Memory) ULinker(Root, 0);
}
