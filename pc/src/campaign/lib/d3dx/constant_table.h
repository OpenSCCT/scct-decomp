// constant_table.h -- D3DX 9: the constants of a shader, by name
//
// The interface has the public names of Direct3D 9. The other names are invented.
#ifndef CAMPAIGN_LIB_D3DX_CONSTANT_TABLE_H
#define CAMPAIGN_LIB_D3DX_CONSTANT_TABLE_H

#include "../directx/d3d9_device.h"
#include "buffer.h"
#include "math_types.h"
#include "shader_tokens.h"

extern "C" __declspec(selectany) const GUID IID_ID3DXConstantTable =
    {0x9dca3190, 0x38b9, 0x4fc3, {0x92, 0xe3, 0x39, 0xc6, 0xdd, 0xfb, 0x35, 0x8b}};

// A constant: its number, its name, or the address of an entry with the sign turned round.
typedef const char *D3DXHANDLE;

// Handles up to here are numbers. The last two are not given out.
#define LAST_NUMBER_HANDLE 0xffff
#define NUMBER_HANDLE_LIMIT 0xfffe

enum D3DXREGISTER_SET {
    D3DXRS_BOOL,
    D3DXRS_INT4,
    D3DXRS_FLOAT4,
    D3DXRS_SAMPLER
};

enum D3DXPARAMETER_CLASS {
    D3DXPC_SCALAR,
    D3DXPC_VECTOR,
    D3DXPC_MATRIX_ROWS,
    D3DXPC_MATRIX_COLUMNS,
    D3DXPC_OBJECT,
    D3DXPC_STRUCT
};

enum D3DXPARAMETER_TYPE {
    D3DXPT_VOID,
    D3DXPT_BOOL,
    D3DXPT_INT,
    D3DXPT_FLOAT
};

struct D3DXCONSTANTTABLE_DESC {
    const char *Creator;
    DWORD Version;
    UINT Constants;
};

struct D3DXCONSTANT_DESC {
    const char *Name;
    D3DXREGISTER_SET RegisterSet;
    UINT RegisterIndex;
    UINT RegisterCount;
    D3DXPARAMETER_CLASS Class;
    D3DXPARAMETER_TYPE Type;
    UINT Rows;
    UINT Columns;
    UINT Elements;
    UINT StructMembers;
    UINT Bytes;
    const void *DefaultValue;
};

struct ID3DXConstantTable : public ID3DXBuffer {
    virtual HRESULT __stdcall GetDesc(D3DXCONSTANTTABLE_DESC *desc) = 0;
    virtual HRESULT __stdcall GetConstantDesc(
        D3DXHANDLE constant, D3DXCONSTANT_DESC *desc, UINT *count) = 0;
    virtual D3DXHANDLE __stdcall GetConstant(D3DXHANDLE parent, UINT index) = 0;
    virtual D3DXHANDLE __stdcall GetConstantByName(D3DXHANDLE parent, const char *name) = 0;
    virtual D3DXHANDLE __stdcall GetConstantElement(D3DXHANDLE constant, UINT index) = 0;
    virtual HRESULT __stdcall SetDefaults(IDirect3DDevice9 *device) = 0;
    virtual HRESULT __stdcall SetValue(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const void *data, UINT size) = 0;
    virtual HRESULT __stdcall SetBool(
        IDirect3DDevice9 *device, D3DXHANDLE constant, BOOL value) = 0;
    virtual HRESULT __stdcall SetBoolArray(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const BOOL *values, UINT count) = 0;
    virtual HRESULT __stdcall SetInt(
        IDirect3DDevice9 *device, D3DXHANDLE constant, INT value) = 0;
    virtual HRESULT __stdcall SetIntArray(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const INT *values, UINT count) = 0;
    virtual HRESULT __stdcall SetFloat(
        IDirect3DDevice9 *device, D3DXHANDLE constant, FLOAT value) = 0;
    virtual HRESULT __stdcall SetFloatArray(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const FLOAT *values, UINT count) = 0;
    virtual HRESULT __stdcall SetVector(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXVECTOR4 *vector) = 0;
    virtual HRESULT __stdcall SetVectorArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const D3DXVECTOR4 *vectors, UINT count) = 0;
    virtual HRESULT __stdcall SetMatrix(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX *matrix) = 0;
    virtual HRESULT __stdcall SetMatrixArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const D3DXMATRIX *matrices, UINT count) = 0;
    virtual HRESULT __stdcall SetMatrixPointerArray(IDirect3DDevice9 *device,
        D3DXHANDLE constant, const D3DXMATRIX **matrices, UINT count) = 0;
    virtual HRESULT __stdcall SetMatrixTranspose(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX *matrix) = 0;
    virtual HRESULT __stdcall SetMatrixTransposeArray(IDirect3DDevice9 *device,
        D3DXHANDLE constant, const D3DXMATRIX *matrices, UINT count) = 0;
    virtual HRESULT __stdcall SetMatrixTransposePointerArray(IDirect3DDevice9 *device,
        D3DXHANDLE constant, const D3DXMATRIX **matrices, UINT count) = 0;
};

// A type in the table, behind the offset that the constant names.
struct ConstantType {
    WORD Class;
    WORD Type;
    WORD Rows;
    WORD Columns;
    WORD Elements;
    WORD StructMembers;
    DWORD StructMemberInfo;
};

// A member of a structure: the offsets of its name and its type.
struct ConstantMember {
    DWORD Name;
    DWORD TypeInfo;
};

// A constant that a caller asked for and that the table does not hold as such: an element of an
// array or a member of a structure.
struct ConstantEntry {
    ConstantInfo Constant;
    ConstantType Type;
    ConstantEntry *Next;
};

#define CONSTANT_ENTRY_LISTS 11

// The shape of the numbers that a caller hands over.
struct ConstantValue {
    int Class;
    int Type;
    UINT Rows;
    UINT Columns;
    UINT Elements;
};

// A single number of a caller.
union ConstantNumber {
    INT Integer;
    FLOAT Float;
};

class CD3DXConstantTable : public ID3DXConstantTable {
public:
    CD3DXConstantTable();                                                           // 0x6975c8
    ~CD3DXConstantTable();                                                          // 0x695ba0

    HRESULT __stdcall QueryInterface(const GUID &iid, void **out);                  // 0x6969ed
    unsigned long __stdcall AddRef();
    unsigned long __stdcall Release();                                              // 0x696a52
    void *__stdcall GetBufferPointer();
    unsigned long __stdcall GetBufferSize();
    HRESULT __stdcall GetDesc(D3DXCONSTANTTABLE_DESC *desc);                        // 0x696a85
    HRESULT __stdcall GetConstantDesc(
        D3DXHANDLE constant, D3DXCONSTANT_DESC *desc, UINT *count);                 // 0x696ae2
    D3DXHANDLE __stdcall GetConstant(D3DXHANDLE parent, UINT index);                // 0x696c32
    D3DXHANDLE __stdcall GetConstantByName(D3DXHANDLE parent, const char *name);    // 0x696d31
    D3DXHANDLE __stdcall GetConstantElement(D3DXHANDLE constant, UINT index);       // 0x6970b1
    HRESULT __stdcall SetDefaults(IDirect3DDevice9 *device);                        // 0x697134
    HRESULT __stdcall SetValue(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const void *data, UINT size); // 0x69726e
    HRESULT __stdcall SetBool(
        IDirect3DDevice9 *device, D3DXHANDLE constant, BOOL value);                 // 0x6972aa
    HRESULT __stdcall SetBoolArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const BOOL *values, UINT count);                                            // 0x6972dd
    HRESULT __stdcall SetInt(
        IDirect3DDevice9 *device, D3DXHANDLE constant, INT value);                  // 0x697312
    HRESULT __stdcall SetIntArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const INT *values, UINT count);                                             // 0x697349
    HRESULT __stdcall SetFloat(
        IDirect3DDevice9 *device, D3DXHANDLE constant, FLOAT value);                // 0x697382
    HRESULT __stdcall SetFloatArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const FLOAT *values, UINT count);                                           // 0x6973b9
    HRESULT __stdcall SetVector(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXVECTOR4 *vector);  // 0x6973f2
    HRESULT __stdcall SetVectorArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const D3DXVECTOR4 *vectors, UINT count);                                    // 0x69742b
    HRESULT __stdcall SetMatrix(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX *matrix);   // 0x697467
    HRESULT __stdcall SetMatrixArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const D3DXMATRIX *matrices, UINT count);                                    // 0x6974a4
    HRESULT __stdcall SetMatrixPointerArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const D3DXMATRIX **matrices, UINT count);                                   // 0x6974e0
    HRESULT __stdcall SetMatrixTranspose(
        IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX *matrix);   // 0x69751c
    HRESULT __stdcall SetMatrixTransposeArray(IDirect3DDevice9 *device, D3DXHANDLE constant,
        const D3DXMATRIX *matrices, UINT count);                                    // 0x697554
    HRESULT __stdcall SetMatrixTransposePointerArray(IDirect3DDevice9 *device,
        D3DXHANDLE constant, const D3DXMATRIX **matrices, UINT count);              // 0x69758b

private:
    friend HRESULT __stdcall D3DXCreateConstantTable(UINT size, ID3DXConstantTable **table);

    UINT CountRegisters(const ConstantInfo *constant, const ConstantType *type);    // 0x695c25
    HRESULT GetHeader(const ConstantTableHeader **header);                          // 0x695cc4
    HRESULT FindConstant(D3DXHANDLE handle, const ConstantInfo **constant,
        const ConstantType **type, UINT *count);                                    // 0x695ce4
    D3DXHANDLE AddEntry(const ConstantInfo *constant, const ConstantType *type);    // 0x695e28
    HRESULT SetNumbers(IDirect3DDevice9 *device, D3DXHANDLE handle, ConstantValue *value,
        const ConstantNumber *numbers);                                             // 0x695eae
    HRESULT SetNumbers(IDirect3DDevice9 *device, D3DXHANDLE handle, ConstantValue *value,
        const ConstantNumber **numbers);                                            // 0x696536

    // The place behind an offset of the table. An offset of zero stands for nothing.
    const BYTE *GetPlace(DWORD offset)
    {
        return offset ? Data + offset : NULL;
    }

    DWORD ReferenceCount;
    UINT Size;
    BYTE *Data;
    ConstantEntry *Entries[CONSTANT_ENTRY_LISTS];
};

HRESULT __stdcall D3DXCreateConstantTable(UINT size, ID3DXConstantTable **table);   // 0x6975ee

#endif // CAMPAIGN_LIB_D3DX_CONSTANT_TABLE_H
