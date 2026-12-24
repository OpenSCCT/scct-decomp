// function.h -- UFunction
#ifndef CAMPAIGN_OBJECT_FUNCTION_H
#define CAMPAIGN_OBJECT_FUNCTION_H

#define UNREAL_FUNCTION_H               // this header takes the place of unreal_function.h

#include "field.h"

// The program's side of a script function.
typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);

// UFunction::FunctionFlags, as the script packages use them
enum {
    FUNC_Final       = 0x00000001,
    FUNC_Defined     = 0x00000002,
    FUNC_Iterator    = 0x00000004,
    FUNC_Latent      = 0x00000008,
    FUNC_PreOperator = 0x00000010,
    FUNC_Singular    = 0x00000020,
    FUNC_Net         = 0x00000040,
    FUNC_NetReliable = 0x00000080,
    FUNC_Simulated   = 0x00000100,
    FUNC_Exec        = 0x00000200,
    FUNC_Native      = 0x00000400,      // the program holds the code
    FUNC_Event       = 0x00000800,
    FUNC_Operator    = 0x00001000,
    FUNC_Static      = 0x00002000,
    FUNC_NoExport    = 0x00004000,
    FUNC_Const       = 0x00008000,
    FUNC_Invariant   = 0x00010000,
    FUNC_Public      = 0x00020000,
    FUNC_Private     = 0x00040000,
    FUNC_Protected   = 0x00080000,
    FUNC_Delegate    = 0x00100000
};

// Core.Function: 0x7c bytes, 35 virtual functions (table at 0x11133348)
class UFunction : public UStruct {
public:
    UFunction() {}                                      // 0x3e5c50
    UFunction(UStruct *InSuper);
    virtual ~UFunction() { ConditionalDestroy(); }

    UBOOL MergeBools();                                 // 0x3e5c70: 0
    void Bind();                                        // 0x3e51d0
    UStruct *GetInheritanceSuper();                     // 0x3e5c80: 0
    void Link(FArchive &Ar, UBOOL Props);               // 0x3e6cb0
    void PostLoad();                                    // 0x3e3bf0
    void Serialize(FArchive &Ar);                       // 0x3e5a50
    UProperty *GetReturnProperty();                     // 0x3e5af0; the name is invented

    DWORD  FunctionFlags;       // FUNC_ bits
    _WORD  iNative;             // the bytecode number of the function, or 0
    BYTE   OperPrecedence;      // of an operator; unproved
    BYTE   NumParms;
    _WORD  ParmsSize;           // bytes of the parameters, which come first in the locals
    _WORD  ReturnValueOffset;   // of the return value in the locals, or 0xffff
    Native Func;                // the code: the program's or UObject::ProcessInternal

    UFunction *GetSuperFunction() const { return (UFunction *)SuperField; }

    DECLARE_LAZY_CLASS_IN(UFunction, L"Core")
};

#endif // CAMPAIGN_OBJECT_FUNCTION_H
