// linker_tables.cpp -- copies and entries of the tables of a package file
#include "linker.h"

// The copy of a table of exports (0x3dc9b0)
template TArray<FObjectExport>::TArray(const TArray<FObjectExport> &Other);
// An entry of the table of generations, counted from its end (0x3d7350)
template FGenerationInfo &TArray<FGenerationInfo>::Last(INT Count);
