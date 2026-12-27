// ufunction.h -- UFunction, a script function
#ifndef VERSUS_OBJECT_UFUNCTION_H
#define VERSUS_OBJECT_UFUNCTION_H

#include "struct.h"
#include "../script/frame.h"

class UFunction : public UStruct {
public:
    DWORD  FunctionFlags;
    Native Func;                    // the native function, or UObject::ProcessInternal
    _WORD  iNative;                 // its bytecode token, or 0
    _WORD  RepOffset;               // in Script, of the condition for sending the call over the network
    _WORD  ParmsSize;
    _WORD  ReturnValueOffset;       // 0xffff without a return value
    BYTE   OperPrecedence;
    BYTE   NumParms;

    static void InternalConstructor(void *Mem);

    virtual ~UFunction();
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL MergeBools() { return 0; }
    virtual void Bind();
    virtual UStruct *GetInheritanceSuper() { return 0; }
    virtual void Link(FArchive &Ar, UBOOL LinkProperties);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UFunction *GetSuperFunction() const { return static_cast<UFunction *>(SuperField); }
};

inline FFrame::FFrame(UObject *InObject, UStruct *InNode, INT CodeOffset, void *InLocals)
    : Node(InNode), Object(InObject), Code(&InNode->Script(CodeOffset)), Locals((BYTE *)InLocals) {}

#endif // VERSUS_OBJECT_UFUNCTION_H
