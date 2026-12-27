// script_frame.h -- the script interpreter's frame and the helpers script natives use
#ifndef VERSUS_SCRIPT_SCRIPT_FRAME_H
#define VERSUS_SCRIPT_SCRIPT_FRAME_H

#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/object_unmerged.h"
#include "../object/property_globals.h"
#include "../core/output_device.h"
#include "frame.h"

#define EX_DebugInfo 0x42       // bytecode token of a debugger line record

// the property the last variable expression addressed

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_UBOOL_OPTX(Var, Def) DWORD Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT_OPTX(Var, Def) FLOAT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME(Var) FName Var; Var.Index = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME_OPTX(Var, Def) FName Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR_OPTX(Var, Def) FVector Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR_OPTX(Var, Def) FRotator Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE_OPTX(Var, Def) BYTE Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_INT_OPTX(Var, Def) INT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_STRUCT(Type, Var) Type Var; Stack.Step(Stack.Object, &Var)
// An out parameter: Var points at the script variable, or at a local when the expression
// was not a variable.
#define P_GET_FLOAT_REF(Var) \
    FLOAT Var##T = 0.0f; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FLOAT *Var = GPropAddr ? (FLOAT *)GPropAddr : &Var##T
#define P_GET_INT_REF(Var) \
    INT Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    INT *Var = GPropAddr ? (INT *)GPropAddr : &Var##T
#define P_GET_NAME_REF(Var) \
    FName Var##T; Var##T.Index = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FName *Var = GPropAddr ? (FName *)GPropAddr : &Var##T
#define P_GET_OBJECT_REF(Cls, Var) \
    Cls *Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    Cls **Var = GPropAddr ? (Cls **)GPropAddr : &Var##T
#define P_GET_VECTOR_REF(Var) \
    FVector Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FVector *Var = GPropAddr ? (FVector *)GPropAddr : &Var##T
#define P_GET_ROTATOR_REF(Var) \
    FRotator Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FRotator *Var = GPropAddr ? (FRotator *)GPropAddr : &Var##T
#define P_FINISH Stack.Code++

#endif // VERSUS_UNREAL_SCRIPT_H
