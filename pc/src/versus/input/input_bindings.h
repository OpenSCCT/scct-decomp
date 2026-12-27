// input_bindings.h -- UInput and the commands its key bindings are compiled into
//
// Offsets and vtable slots come from the retail code at 0xfbf60-0xff140. The command classes have
// no names in retail; theirs are invented from the binding keyword each one is built for.
#ifndef VERSUS_INPUT_INPUT_BINDINGS_H
#define VERSUS_INPUT_INPUT_BINDINGS_H

#include "../object/function_core.h"
#include "../core/exec.h"
#include "../core/core_globals.h"
#include "../core/output_device.h"
#include "input_keys.h"
#include "../object/subsystem.h"
#include "input.h"
#include "../actor/actor.h"
#include "../object/property_types.h"

enum { CPF_Input = 0x4 };

class UViewport : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
INT unk_28[2];
    AActor *Actor;              // 0x30
};

class UEnum : public UField {
public:
    TArray<FName> Names;        // 0x30
};

#include "input_alias.h"
#include "../core/array_add_item.h"
#include "../core/array_empty_all.h"
#include "../core/array_shrink.h"
#include "../core/array_shrink_items.h"

typedef char UInputSizeCheck[sizeof(UInput) == 0x1b5c ? 1 : -1];

#endif
