// Work item 0192: Versus RVA 0xe2fc0-0xe3074 (LTCG-compiled object).
// 0xe2fc0: a script event thunk (name index 0xb4d, not recovered) taking an
//          FString and a DWORD; class not identified, neutral names.
// 0xe3050: C++ property constructor of a UProperty subclass whose vtable is
//          retail 0x10c0c948 (class not identified, neutral name). Same shape
//          as 0x60380: LTCG passes this in ESI and InOffset in ECX.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../object/property_base.h"

class UClass;
class UFunction;

// ---------------------------------------------------------------------------
// RVA 0xe2fc0
class UnnamedObject_e2fc0 : public UObject
{
public:
    virtual void AddCppProperty(UProperty *Property);
void eventUnnamed_b4d(const FString &S, DWORD D);
};

void UnnamedObject_e2fc0::eventUnnamed_b4d(const FString &S, DWORD D)
{
    struct Unnamed_b4d_Parms
    {
        FString S;
        DWORD D;
    } Parms;
    Parms.S = S;
    Parms.D = D;
    ProcessEvent(FindFunctionChecked(NAME_ClientMessage), &Parms);
}

// ---------------------------------------------------------------------------
// Scaffolding for the link, not part of the unit.
void Driver_e2fc0(UnnamedObject_e2fc0 *O, const FString &S, DWORD D)
{
    O->eventUnnamed_b4d(S, D);
    O->eventUnnamed_b4d(S, D + 1);
    O->eventUnnamed_b4d(S, D + 2);
}
