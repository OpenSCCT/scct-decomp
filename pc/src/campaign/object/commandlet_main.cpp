// commandlet_main.cpp -- a program of the command line that a script defines
#include "../core/fstring_inline.h"
#include "class.h"
#include "commandlet.h"
#include "function.h"

extern UBOOL GIsScriptable;             // 0x11232790: script functions may run

// The test that an object is a function, a function of its own here (0x3d8a10).
// VIEW: part of class.h
template<> UFunction *Cast<UFunction>(UObject *Src);

// UObject::FindFunction: no function is found while scripts may not run
// VIEW: part of UObject, to be joined with object.h
inline UFunction *UObject::FindFunction(FName InName, UBOOL Global)
{
    if (!GIsScriptable)
        return 0;
    return Cast<UFunction>(FindObjectField(InName, Global));
}

// VIEW: part of UCommandlet, to be joined with commandlet.h
class UScriptedCommandlet : public UCommandlet {
public:
    INT Main(const TCHAR *Parms);
    INT eventMain(const FString &InParms);
};

// UCommandlet::eventMain (0x3dc4d0): runs the script function Main
INT UScriptedCommandlet::eventMain(const FString &InParms)
{
    struct {
        FString InParms;
        INT     ReturnValue;
    } Parms;
    Parms.InParms = InParms;
    ProcessEvent(FindFunction(NAME_Main), &Parms);
    return Parms.ReturnValue;
}

// UCommandlet::Main (0x3dc8e0): a commandlet that is not written in C++ runs its script function
INT UScriptedCommandlet::Main(const TCHAR *Parms)
{
    FString Text(Parms);
    return eventMain(Text);
}
