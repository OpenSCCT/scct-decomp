// script_delegate.h -- a script delegate (Versus)
#ifndef VERSUS_SCRIPT_SCRIPT_DELEGATE_H
#define VERSUS_SCRIPT_SCRIPT_DELEGATE_H

#include "../core/name.h"

class UObject;

// A function name and the object it is called on.
struct FScriptDelegate {
    UObject *Object;
    FName    FunctionName;
};

#endif
