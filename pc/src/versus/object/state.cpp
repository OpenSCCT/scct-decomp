// state.cpp -- a script state's fields, stored after its structure's

#include "../core/archive.h"
#include "../core/qword.h"
#include "state.h"

typedef unsigned short WORD;

// UState::Serialize
void UState::Serialize(FArchive &Ar)
{
    UStruct::Serialize(Ar);
    Ar << ProbeMask << IgnoreMask << LabelTableOffset << StateFlags;
}
