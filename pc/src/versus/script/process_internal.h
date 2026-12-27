// process_internal.h -- the object, function and frame members the script runners read
#ifndef VERSUS_SCRIPT_PROCESS_INTERNAL_H
#define VERSUS_SCRIPT_PROCESS_INTERNAL_H

#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/property_globals.h"
#include "../object/object.h"
#include "../core/qword.h"
#include "../object/property_base.h"
#include "../object/ufunction.h"


// UFunction::FunctionFlags bits.
enum {
    FUNC_Singular = 0x00000020,     // must not re-enter on the same object
    FUNC_Native   = 0x00000400      // guess: the bit the event caller tests before the remote hook
};

// guess: the UProperty::PropertyFlags bit of a parameter whose value is copied back.
enum { CPF_OutParm = 0x00000100 };

// The most out parameters one call can copy back: the record array is 0x80 bytes.
enum { MAX_FUNC_PARMS = 16 };

// An out parameter to copy back after the call.
struct FOutParmRec {
    UProperty *Property;
    BYTE      *PropAddr;
};

// the property the last variable expression addressed

#endif // VERSUS_PROCESS_INTERNAL_H
