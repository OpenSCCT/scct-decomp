// state.h -- UState, a script state: which events it lets through and where its labels are
#ifndef VERSUS_OBJECT_STATE_H
#define VERSUS_OBJECT_STATE_H

#include "../core/qword.h"
#include "struct.h"
#include "field_hash.h"

// Core packs its structures to four bytes.
#pragma pack(push, 4)
class UState : public UStruct {
public:
    QWORD      ProbeMask;           // the events that the state handles, one bit each
    QWORD      IgnoreMask;          // the events that it does not ignore
    DWORD      StateFlags;
    _WORD      LabelTableOffset;    // in Script
    FFieldHash FieldHash;           // the fields by name

    UState() {}
    void InitNative(ENativeConstructor, DWORD Size, FName InName, FName InPackageName, DWORD InFlags,
        UStruct *InSuperState);
    static void InternalConstructor(void *Mem);

    virtual ~UState();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void Link(FArchive &Ar, UBOOL LinkProperties);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UState *GetSuperState() const { return static_cast<UState *>(SuperField); }
};
#pragma pack(pop)

#endif // VERSUS_OBJECT_STATE_H
