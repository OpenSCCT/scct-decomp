// versus_state_serialize.cpp -- a script state's fields, stored after its structure's

#include "versus_core_archive.h"

typedef unsigned short WORD;
typedef unsigned __int64 QWORD;

class UStruct {
public:
    virtual void Serialize(FArchive &Ar);

    INT unk_4[25];
};

class UState : public UStruct {
public:
    virtual void Serialize(FArchive &Ar);

    QWORD ProbeMask;
    QWORD IgnoreMask;
    DWORD StateFlags;
    WORD LabelTableOffset;
};

// UState::Serialize
void UState::Serialize(FArchive &Ar)
{
    UStruct::Serialize(Ar);
    Ar << ProbeMask << IgnoreMask << LabelTableOffset << StateFlags;
}
