// script_params.h -- parameter readers of script natives for the kinds that script_frame.h leaves out
#ifndef CAMPAIGN_SCRIPT_SCRIPT_PARAMS_H
#define CAMPAIGN_SCRIPT_SCRIPT_PARAMS_H

#include "script_frame.h"

#define P_GET_OBJECT_OPTX(Cls, Var, Def) Cls *Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_STRUCT_OPTX(Type, Var, Def) Type Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_STR_OPTX(Var, Def) FString Var = Def; Stack.Step(Stack.Object, &Var)
// Out parameters: Var points at the script variable, or at a local when the expression was not a variable.
#define P_GET_UBOOL_REF(Var) \
    DWORD Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    DWORD *Var = GPropAddr ? (DWORD *)GPropAddr : &Var##T
#define P_GET_BYTE_REF(Var) \
    BYTE Var##T = 0; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    BYTE *Var = GPropAddr ? (BYTE *)GPropAddr : &Var##T
#define P_GET_STR_REF(Var) \
    FString Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    FString *Var = GPropAddr ? (FString *)GPropAddr : &Var##T
#define P_GET_STRUCT_REF(Type, Var) \
    Type Var##T; GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : &Var##T

#endif // CAMPAIGN_SCRIPT_SCRIPT_PARAMS_H
