/* native_arguments.h -- how the natives of the script machine that are written in C read their arguments

   The receiver comes in ecx, the frame and the place of the result on the stack. A C function gets
   that with __fastcall and a second parameter, for edx, that nothing reads. */
#ifndef VERSUS_SCRIPT_NATIVE_ARGUMENTS_H
#define VERSUS_SCRIPT_NATIVE_ARGUMENTS_H

#include "native_registration.h"
#include "vm_property_context.h"

#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, struct ScriptFrame *frame, \
                         result_type *result)

typedef struct Vector { float x, y, z; } Vector;
typedef struct Rotator { int pitch, yaw, roll; } Rotator;

/* A script node; only the member the jump handlers read is known. */
typedef struct ScriptNode {
    unsigned char unk_00[0x3c];
    unsigned char *script;
} ScriptNode;

typedef int (__cdecl *Rand)(void);
__declspec(dllimport) int __cdecl rand(void);
double __cdecl sin(double), cos(double), tan(double), asin(double), acos(double);
double __cdecl atan2(double, double), exp(double), log(double), sqrt(double);
double __cdecl pow(double, double), fmod(double, double);

/* Evaluates the next expression of the script into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    native_table[opcode](receiver, opcode, frame, result);
}

typedef void (__fastcall *PropertyWritten)(struct ScriptObject *, const void *, void *);

/* Evaluates an expression that may be a variable and returns the address of the variable, whose
   owner is told of the change. An expression without an address leaves its value in fallback. */
static __forceinline void *write_address(struct ScriptFrame *frame, void *fallback)
{
    struct ScriptObject *owner;
    void *address;
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    property_address = 0;
    native_table[opcode](receiver, opcode, frame, fallback);
    owner = property_owner;
    if (owner) {
        PropertyWritten *vtable = *(PropertyWritten **)owner;
        vtable[21](owner, vtable, property_descriptor);
    }
    address = property_address;
    return address ? address : fallback;
}

#endif
