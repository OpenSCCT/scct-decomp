// versus_core_serialize_expr.cpp -- UStruct::SerializeExpr, which walks the bytecode of a script
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "versus_core_archive.h"
#include "versus_core_expr_token.h"

class UObject;

// One entry of a state's label table.
struct FLabelEntry {
    FName Name;
    INT   iCode;
};

// RVA 0x3d9d0, defined here so that the link gives it the convention of the executable.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FLabelEntry &Label)
{
    Ar << Label.Name;
    Ar << Label.iCode;
    return Ar;
}

void appMemcpy(void *Dest, const void *Src, INT Count);

class FSArray {
public:
    BYTE &operator()(INT i) { return Data[i]; }

    BYTE *Data;
    INT   ArrayNum;
};

class UStruct {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();
    virtual void AddCppProperty();
    virtual void VirtualSlot23();
    virtual void Bind();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void Link();
    virtual void SerializeBin();
    virtual void SerializeTaggedProperties();
    virtual void CleanupDestroyed();
    virtual EExprToken SerializeExpr(INT &iCode, FArchive &Ar);

    BYTE    unk_4[0x3c - 0x4];
    FSArray Script;
};

// UStruct::SerializeExpr
EExprToken UStruct::SerializeExpr(INT &iCode, FArchive &Ar)
{
#define XFER(T)                         \
    {                                   \
        Ar << *(T *)&Script(iCode);     \
        iCode += sizeof(T);             \
    }

    XFER(BYTE);
    EExprToken Expr = (EExprToken)Script(iCode - 1);
    if (Expr >= EX_FirstNative) {
        while (SerializeExpr(iCode, Ar) != EX_EndFunctionParms)
            ;
    } else if (Expr >= EX_ExtendedNative) {
        XFER(BYTE);
        while (SerializeExpr(iCode, Ar) != EX_EndFunctionParms)
            ;
    } else {
        switch (Expr) {
        case EX_Stop:
        case EX_Nothing:
        case EX_EndFunctionParms:
        case EX_Self:
        case EX_IntZero:
        case EX_IntOne:
        case EX_True:
        case EX_False:
        case EX_NoObject:
        case EX_BoolVariable:
        case EX_IteratorPop:
        case EX_IteratorNext:
            break;
        case EX_PrimitiveCast:
            XFER(BYTE);
            SerializeExpr(iCode, Ar);
            break;
        case EX_Let:
        case EX_LetBool:
        case EX_LetDelegate:
            SerializeExpr(iCode, Ar);
            SerializeExpr(iCode, Ar);
            break;
        case EX_Jump:
            XFER(_WORD);
            break;
        case EX_FinalFunction:
            XFER(UObject *);
            while (SerializeExpr(iCode, Ar) != EX_EndFunctionParms)
                ;
            break;
        case EX_VirtualFunction:
        case EX_GlobalFunction:
            XFER(FName);
            while (SerializeExpr(iCode, Ar) != EX_EndFunctionParms)
                ;
            break;
        case EX_DelegateFunction:
            XFER(UObject *);
            XFER(FName);
            break;
        case EX_DynArrayInsert:
            SerializeExpr(iCode, Ar);
            SerializeExpr(iCode, Ar);
            SerializeExpr(iCode, Ar);
            break;
        case EX_ClassContext:
        case EX_Context:
            SerializeExpr(iCode, Ar);
            XFER(_WORD);
            XFER(BYTE);
            SerializeExpr(iCode, Ar);
            break;
        case EX_New:
            SerializeExpr(iCode, Ar);
            // fall through
        case EX_DynArrayRemove:
            SerializeExpr(iCode, Ar);
            SerializeExpr(iCode, Ar);
            SerializeExpr(iCode, Ar);
            break;
        case EX_IntConst:
        case EX_FloatConst:
            XFER(INT);
            break;
        case EX_StringConst:
            do
                XFER(BYTE)
            while (Script(iCode - 1));
            break;
        case EX_LocalVariable:
        case EX_InstanceVariable:
        case EX_DefaultVariable:
        case EX_ObjectConst:
        case EX_NativeParm:
            XFER(UObject *);
            break;
        case EX_RotationConst:
        case EX_VectorConst:
            XFER(INT);
            XFER(INT);
            XFER(INT);
            break;
        case EX_ByteConst:
        case EX_IntConstByte:
            XFER(BYTE);
            break;
        case EX_Switch:
            XFER(BYTE);
            SerializeExpr(iCode, Ar);
            break;
        case EX_Iterator:
            SerializeExpr(iCode, Ar);
            XFER(_WORD);
            break;
        case EX_Case: {
            XFER(_WORD);
            _WORD Offset;
            appMemcpy(&Offset, &Script(iCode - sizeof(_WORD)), sizeof(_WORD));
            if (Offset != 0xffff)
                SerializeExpr(iCode, Ar);
            break;
        }
        case EX_LabelTable:
            for (;;) {
                FLabelEntry *Label = (FLabelEntry *)&Script(iCode);
                XFER(FLabelEntry);
                if (Label->Name.Index == 0)
                    break;
            }
            break;
        case EX_JumpIfNot:
        case EX_Assert:
        case EX_Skip:
            XFER(_WORD);
            SerializeExpr(iCode, Ar);
            break;
        case EX_StructCmpEq:
        case EX_StructCmpNe:
            XFER(UObject *);
            // fall through
        case EX_DynArrayElement:
        case EX_ArrayElement:
            SerializeExpr(iCode, Ar);
            // fall through
        case EX_Return:
        case EX_GotoLabel:
            SerializeExpr(iCode, Ar);
            break;
        case EX_MetaCast:
        case EX_DynamicCast:
        case EX_StructMember:
            XFER(UObject *);
            // fall through
        case EX_EatString:
        case EX_DynArrayLength:
            SerializeExpr(iCode, Ar);
            break;
        case EX_NameConst:
        case EX_DelegateProperty:
            XFER(FName);
            break;
        default:    // not a token; the jump table keeps this apart from the empty cases
            return Expr;
        }
    }
    return Expr;
#undef XFER
}

// Scaffolding for the link, not part of the unit: the function is reached through its vtable.
void Escape(void *);
void Driver_SerializeExpr()
{
    static UStruct Struct;
    Escape(&Struct);
}
