// array_record_destructors.cpp -- destructors of objects whose arrays sit in records
//
// Each owner holds an array inside a record or inside an array class derived from TArray. The
// compiler writes the record's destructor. The owner's destructor expands it, its exception
// clean-up calls it. UStaticMeshInstance and the two members of FDoorsAndSwitchesForOneKey are
// known from the script packages. The other names are the address of the destructor or a size.
#include "../core/member_array_types.h"
#include "../object/object_destroy.h"

// The array member of a script class. The compiler writes the destructor.
template<class T> class TArrayNoInit : public TArray<T> {
};

// The doors and switches one key opens, an element of ASLift.DoorsAndSwitches.
struct FDoorsAndSwitchesForOneKey {
    TArrayNoInit<class AMover *> Doors;
    TArrayNoInit<class ASInterrupteur *> Switches;
};

// Vertex colours of a static mesh instance. The name is invented.
struct FInstanceColors {
    BYTE unk_0[0x4];
    TArray<FElement_4> Colors;
};

class UStaticMeshInstance : public UObject {
public:
    virtual ~UStaticMeshInstance();
    TArray<FStaticMeshLightInfo> Lights;
    FInstanceColors unk_34;
};

// Its destructor is at 0x861f0. The name follows render/render_data_destructors.cpp.
struct FMeshVertexStream {
    BYTE unk_0[0x8];
    TArray<FElement_20> unk_8;
    BYTE unk_14[0x14];
};

struct UnnamedClass_861a0 {
    BYTE unk_0[0x14];
    FMeshVertexStream unk_14;
    BYTE unk_3c[0x8];
    TArray<_WORD> unk_44;
};

// An array without a capacity field.
class FSimpleArray {
public:
    void *Data;
    INT ArrayNum;
};

template<class T> class TSimpleArray : public FSimpleArray {
public:
    ~TSimpleArray();                    // 0xf2c0 for bytes
};

// Its destructor is at 0xa8cc0.
struct FRecord_30 {
    BYTE unk_0[0x4];
    TArray<FElement_28> unk_4;
    BYTE unk_10[0x20];
};

struct FModelRecord_38 {
    FRecord_30 unk_0;
    TSimpleArray<BYTE> unk_30;
};

// UStaticMeshInstance::~UStaticMeshInstance
UStaticMeshInstance::~UStaticMeshInstance()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_ArrayRecords(FDoorsAndSwitchesForOneKey *Doors, UStaticMeshInstance *Instance,
    UnnamedClass_861a0 *Unnamed, FModelRecord_38 *Record)
{
    Doors->~FDoorsAndSwitchesForOneKey();
    Instance->UStaticMeshInstance::~UStaticMeshInstance();
    Unnamed->~UnnamedClass_861a0();
    Record->~FModelRecord_38();
}
