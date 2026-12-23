// linker_teardown.cpp -- the destructors of both package linkers, with the locals
// their unwind code gives away
//
// The unwind code converts the linker to its archive half through a stack slot eight bytes below
// the first free one. Two locals that leave no other trace were given slots before it.
#include "linkers.h"
#include "object_destroy.h"

// ULinkerLoad::~ULinkerLoad
//
// FAKEMATCH: the original has two four-byte locals, or parameters of inlined functions, that are
// not identified; Loader and Archive only stand for their slots.
ULinkerLoad::~ULinkerLoad()
{
    UObject *Loader = this;
    FArchive *Archive = this;
    Loader->ConditionalDestroy();
}

// ULinkerSave::~ULinkerSave
//
// FAKEMATCH: the original has two four-byte locals, or parameters of inlined functions, that are
// not identified; Saver and Archive only stand for their slots.
ULinkerSave::~ULinkerSave()
{
    UObject *Saver = this;
    FArchive *Archive = this;
    Saver->ConditionalDestroy();
}
