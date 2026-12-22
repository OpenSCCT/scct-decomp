// versus_core_serialize_expr.cpp -- UStruct::SerializeExpr, which walks the bytecode of a script
#include "versus_build.h"
#include "unreal_types.h"

class UObject;

struct FName {
    INT Index;
};

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Length);
    virtual void SerializeBits(void *Data, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD Num, DWORD Max);
    // The compiler lays overloaded virtual functions out in reverse order of declaration.
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);
};

inline FArchive &operator<<(FArchive &Ar, BYTE &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, _WORD &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, INT &Value)
{
    Ar.Serialize(&Value, sizeof(Value));
    return Ar;
}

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

// The bytecode of a script. The names with a token number are not identified.
enum EExprToken {
    EX_LocalVariable = 0x00,
    EX_InstanceVariable = 0x01,
    EX_DefaultVariable = 0x02,
    EX_Return = 0x04,
    EX_Switch = 0x05,
    EX_Jump = 0x06,
    EX_JumpIfNot = 0x07,
    EX_Stop = 0x08,
    EX_Assert = 0x09,
    EX_Case = 0x0a,
    EX_Nothing = 0x0b,
    EX_LabelTable = 0x0c,
    EX_GotoLabel = 0x0d,
    EX_EatString = 0x0e,
    EX_Let = 0x0f,
    EX_DynArrayElement = 0x10,
    EX_New = 0x11,
    EX_ClassContext = 0x12,
    EX_MetaCast = 0x13,
    EX_LetBool = 0x14,
    EX_EndFunctionParms = 0x16,
    EX_Self = 0x17,
    EX_Skip = 0x18,
    EX_Context = 0x19,
    EX_ArrayElement = 0x1a,
    EX_VirtualFunction = 0x1b,
    EX_FinalFunction = 0x1c,
    EX_IntConst = 0x1d,
    EX_FloatConst = 0x1e,
    EX_StringConst = 0x1f,
    EX_ObjectConst = 0x20,
    EX_NameConst = 0x21,
    EX_RotationConst = 0x22,
    EX_VectorConst = 0x23,
    EX_ByteConst = 0x24,
    EX_IntZero = 0x25,
    EX_IntOne = 0x26,
    EX_True = 0x27,
    EX_False = 0x28,
    EX_NativeParm = 0x29,
    EX_NoObject = 0x2a,
    EX_IntConstByte = 0x2c,
    EX_BoolVariable = 0x2d,
    EX_DynamicCast = 0x2e,
    EX_Iterator = 0x2f,
    EX_IteratorPop = 0x30,
    EX_IteratorNext = 0x31,
    EX_StructCmpEq = 0x32,
    EX_StructCmpNe = 0x33,
    EX_StructMember = 0x36,
    EX_DynArrayLength = 0x37,
    EX_GlobalFunction = 0x38,
    EX_PrimitiveCast = 0x39,
    EX_DynArrayInsert = 0x40,
    EX_DynArrayRemove = 0x41,
    EX_DelegateFunction = 0x43,
    EX_DelegateProperty = 0x44,
    EX_LetDelegate = 0x45,
    EX_ExtendedNative = 0x46,
    EX_FirstNative = 0x56
};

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
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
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
