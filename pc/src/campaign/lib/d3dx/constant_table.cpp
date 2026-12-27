// constant_table.cpp -- D3DX 9: the constants of a shader, by name
//
// The interface has the public names of Direct3D 9. The other names are invented.
#include <ctype.h>
#include <stddef.h>
#include <string.h>

#include "constant_table.h"
#include "d3dx_error.h"

// The kinds of shader that constants can be set for.
#define SHADER_VERSION_2_0 0x200

// Compares a name of the table with the start of a text. Invented name.
static int CompareName(const char *name, const char *text, UINT length)
{
    UINT i;
    for (i = 0; i < length; i++) {
        if (name[i] < text[i]) {
            return -1;
        }
        if (name[i] > text[i]) {
            return 1;
        }
    }
    if (i == length && name[i]) {
        return 1;
    }
    return 0;
}

// Whether two names are the same. Invented name.
static __forceinline BOOL IsSameName(const char *first, const char *second)
{
    return first == second || strcmp(first, second) == 0;
}

// Gives the entries and the table back.
CD3DXConstantTable::~CD3DXConstantTable()
{
    delete[] Data;
    for (int i = 0; i < CONSTANT_ENTRY_LISTS; i++) {
        while (Entries[i]) {
            ConstantEntry *entry = Entries[i];
            Entries[i] = entry->Next;
            delete entry;
        }
    }
}

// Counts the registers that a type takes in the register set of a constant. Invented name.
UINT CD3DXConstantTable::CountRegisters(const ConstantInfo *constant, const ConstantType *type)
{
    if (type->StructMembers) {
        UINT total = 0;
        const ConstantMember *members = (const ConstantMember *)(Data + type->StructMemberInfo);
        for (UINT i = 0; i < type->StructMembers; i++) {
            if (members[i].TypeInfo) {
                const ConstantType *member = (const ConstantType *)(Data + members[i].TypeInfo);
                total += CountRegisters(constant, member) * member->Elements;
            }
        }
        return total;
    }
    int rows;
    int columns;
    if (constant->RegisterSet == D3DXRS_BOOL) {
        return type->Columns * type->Rows;
    }
    if (type->Class != D3DXPC_MATRIX_COLUMNS) {
        columns = type->Columns;
        rows = type->Rows;
    } else {
        columns = type->Rows;
        rows = type->Columns;
    }
    return ((columns + 3) >> 2) * rows;
}

// Gives the start of the table, if there is enough of it. Invented name.
HRESULT CD3DXConstantTable::GetHeader(const ConstantTableHeader **header)
{
    if (Size >= sizeof(ConstantTableHeader)) {
        const ConstantTableHeader *start = (const ConstantTableHeader *)Data;
        if (start->Size >= sizeof(ConstantTableHeader)) {
            *header = start;
            return S_OK;
        }
    }
    return D3DXERR_INVALIDDATA;
}

// Finds the constant behind a handle, its type, and how many constants have its name.
// Invented name.
HRESULT CD3DXConstantTable::FindConstant(D3DXHANDLE handle, const ConstantInfo **constant,
    const ConstantType **type, UINT *count)
{
    if (!handle) {
        return D3DERR_INVALIDCALL;
    }
    if ((DWORD)handle <= LAST_NUMBER_HANDLE) {
        const ConstantTableHeader *header;
        HRESULT result = GetHeader(&header);
        if (FAILED(result)) {
            return result;
        }
        UINT index = (DWORD)handle - 1;
        if (index >= header->Constants) {
            return D3DXERR_INVALIDDATA;
        }
        *constant = (const ConstantInfo *)(Data + header->ConstantInfo
            + index * sizeof(ConstantInfo));
        *type = (const ConstantType *)(Data + (*constant)->TypeInfo);
        if (count) {
            const char *name = (const char *)Data + (*constant)->Name;
            UINT found = 1;
            for (UINT i = 1; index + i < header->Constants; i++) {
                if (!IsSameName(name, (const char *)Data + (*constant)[i].Name)) {
                    break;
                }
                found++;
            }
            *count = found;
        }
        return S_OK;
    }
    if ((int)handle < 0) {
        ConstantEntry *entry = (ConstantEntry *)-(int)handle;
        if (constant) {
            *constant = &entry->Constant;
        }
        if (type) {
            *type = &entry->Type;
        }
        if (count) {
            *count = 1;
        }
        return S_OK;
    }
        D3DXHANDLE found = GetConstantByName(NULL, handle);
        if (!found) {
            return D3DXERR_INVALIDDATA;
        }
        HRESULT result = FindConstant(found, constant, type, count);
        if (FAILED(result)) {
            return result;
        }
    return S_OK;
}

// Gives the handle of a constant that the table does not hold as such. Invented name.
D3DXHANDLE CD3DXConstantTable::AddEntry(const ConstantInfo *constant, const ConstantType *type)
{
    int number = (((constant->RegisterSet << 12) + constant->RegisterIndex) << 12)
        + constant->RegisterCount;
    ConstantEntry **entry = &Entries[number % CONSTANT_ENTRY_LISTS];
    while (*entry) {
        ConstantEntry *other = *entry;
        if (memcmp(&other->Constant, constant, sizeof(ConstantInfo)) == 0
            && memcmp(&other->Type, type, sizeof(ConstantType)) == 0) {
            return (D3DXHANDLE)-(int)*entry;
        }
        entry = &other->Next;
    }
    *entry = new ConstantEntry;
    if (!*entry) {
        return NULL;
    }
    (*entry)->Constant = *constant;
    (*entry)->Type = *type;
    (*entry)->Next = NULL;
    return (D3DXHANDLE)-(int)*entry;
}


// QueryInterface: the interface with an identifier.
HRESULT __stdcall CD3DXConstantTable::QueryInterface(const GUID &iid, void **out)
{
    *out = NULL;
    if (memcmp(&iid, &IID_IUnknown, sizeof(GUID)) == 0) {
        *out = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&iid, &IID_ID3DXBuffer, sizeof(GUID)) == 0) {
        *out = this;
        AddRef();
        return S_OK;
    }
    if (memcmp(&iid, &IID_ID3DXConstantTable, sizeof(GUID)) == 0) {
        *out = this;
        AddRef();
        return S_OK;
    }
    return E_NOINTERFACE;
}

// AddRef: one more reference.
unsigned long __stdcall CD3DXConstantTable::AddRef()
{
    return ++ReferenceCount;
}

// Release: one reference less. The last one deletes the table.
unsigned long __stdcall CD3DXConstantTable::Release()
{
    unsigned long references = ReferenceCount--;
    if (references == 1) {
        delete this;
    }
    return references - 1;
}

// GetBufferPointer: the bytes of the table.
void *__stdcall CD3DXConstantTable::GetBufferPointer()
{
    return Data;
}

// GetBufferSize: how many bytes the table has.
unsigned long __stdcall CD3DXConstantTable::GetBufferSize()
{
    return Size;
}

// GetDesc: describes the table.
HRESULT __stdcall CD3DXConstantTable::GetDesc(D3DXCONSTANTTABLE_DESC *desc)
{
    if (!desc) {
        return D3DERR_INVALIDCALL;
    }
    const ConstantTableHeader *header;
    HRESULT result;
    if (Size >= sizeof(ConstantTableHeader)
        && ((const ConstantTableHeader *)Data)->Size >= sizeof(ConstantTableHeader)) {
        header = (const ConstantTableHeader *)Data;
        result = S_OK;
    } else {
        result = D3DXERR_INVALIDDATA;
    }
    if (FAILED(result)) {
        return result;
    }
    if (header->Creator >= Size) {
        return D3DXERR_INVALIDDATA;
    }
    memset(desc, 0, sizeof(*desc));
    desc->Creator = (const char *)GetPlace(header->Creator);
    desc->Version = header->Version;
    desc->Constants = header->Constants;
    return S_OK;
}

// GetConstantDesc: describes a constant, and those behind it that have the same name.
HRESULT __stdcall CD3DXConstantTable::GetConstantDesc(
    D3DXHANDLE handle, D3DXCONSTANT_DESC *desc, UINT *count)
{
    if (!desc && !count) {
        return D3DERR_INVALIDCALL;
    }
    const ConstantInfo *constant;
    const ConstantType *type;
    UINT found;
    HRESULT result = FindConstant(handle, &constant, &type, &found);
    if (FAILED(result)) {
        return result;
    }
    if (desc) {
        UINT wanted;
        if (!count) {
            wanted = 1;
        } else {
            wanted = *count < found ? *count : found;
        }
        for (UINT i = 0; i < wanted; i++) {
            if (constant->Name >= Size || constant->DefaultValue >= Size) {
                return D3DXERR_INVALIDDATA;
            }
            memset(desc, 0, sizeof(*desc));
            desc->Name = (const char *)GetPlace(constant->Name);
            desc->RegisterSet = (D3DXREGISTER_SET)constant->RegisterSet;
            desc->RegisterIndex = constant->RegisterIndex;
            desc->RegisterCount = constant->RegisterCount;
            desc->Class = (D3DXPARAMETER_CLASS)type->Class;
            desc->Type = (D3DXPARAMETER_TYPE)type->Type;
            desc->Rows = type->Rows;
            desc->Columns = type->Columns;
            desc->Elements = type->Elements;
            desc->StructMembers = type->StructMembers;
            desc->Bytes = desc->Rows * desc->Columns * desc->Elements * sizeof(DWORD);
            desc->DefaultValue = GetPlace(constant->DefaultValue);
            if (wanted) {
                constant++;
                desc++;
                type = (const ConstantType *)(Data + constant->TypeInfo);
            }
        }
    }
    if (count) {
        *count = found;
    }
    return S_OK;
}

// GetConstant: the handle of a constant, or of a member of a structure, by its number.
D3DXHANDLE __stdcall CD3DXConstantTable::GetConstant(D3DXHANDLE parent, UINT index)
{
    D3DXHANDLE result;
    const ConstantInfo *constant;
    const ConstantType *type;
    const ConstantMember *members;
    ConstantInfo place;
    UINT i;
    if (!parent) {
        const ConstantTableHeader *header;
        if (FAILED(GetHeader(&header))) {
            result = NULL;
        goto done;
        }
        if (index >= header->Constants || index >= NUMBER_HANDLE_LIMIT) {
            result = NULL;
        goto done;
        }
        result = (D3DXHANDLE)(index + 1);
        goto done;
    }
    if (FAILED(FindConstant(parent, &constant, &type, NULL))) {
        result = NULL;
        goto done;
    }
    if (index >= type->StructMembers) {
        result = NULL;
        goto done;
    }
    if (type->StructMemberInfo + type->StructMembers * sizeof(ConstantMember) > Size) {
        result = NULL;
        goto done;
    }
    members = (const ConstantMember *)(Data + type->StructMemberInfo);
    place = *constant;
    for (i = 0; members[i].TypeInfo; i++) {
        if (members[i].TypeInfo + sizeof(ConstantType) > Size) {
            result = NULL;
        goto done;
        }
        type = (const ConstantType *)(Data + members[i].TypeInfo);
        UINT registers = CountRegisters(&place, type) * type->Elements;
        if (i == index) {
            DWORD name = members[i].Name;
            if (!name || name >= Size) {
                result = NULL;
        goto done;
            }
            place.RegisterCount = (WORD)registers;
            place.Name = name;
            result = AddEntry(&place, type);
            goto done;
        }
        place.RegisterIndex += (WORD)registers;
    }
    result = NULL;
done:
    return result;
}

// GetConstantByName: follows a path like "lights[2].color".
D3DXHANDLE __stdcall CD3DXConstantTable::GetConstantByName(D3DXHANDLE parent, const char *name)
{
    if (!name) {
        return NULL;
    }
    for (;;) {
        BOOL bMember = 0;
        while (isspace(*name)) {
            name++;
        }
        if (!*name) {
            return parent;
        }
        if (parent && *name == '.') {
            name++;
            while (isspace(*name)) {
                name++;
            }
            bMember = 1;
        }
        if (*name == '@') {
            return NULL;
        }
        if (parent && !bMember && *name == '[') {
            UINT number = 0;
            UINT i = 1;
            while (isspace(name[i])) {
                i++;
            }
            while (isdigit(name[i])) {
                number = number * 10 + name[i] - '0';
                i++;
            }
            while (isspace(name[i])) {
                i++;
            }
            if (name[i] != ']') {
                return NULL;
            }
            parent = GetConstantElement(parent, number);
            if (!parent) {
                return NULL;
            }
            name += i + 1;
            continue;
        }
        if (!isalnum(*name) && *name != '_' && *name != '$') {
            return NULL;
        }
        UINT length = 1;
        while (isalnum(name[length]) || name[length] == '_') {
            length++;
        }
        if (!parent) {
            const ConstantTableHeader *header;
            if (FAILED(GetHeader(&header))) {
                return NULL;
            }
            if (header->ConstantInfo + header->Constants * sizeof(ConstantInfo) > Size) {
                return NULL;
            }
            const ConstantInfo *constants = (const ConstantInfo *)(Data + header->ConstantInfo);
            UINT middle = 0;
            UINT low = 0;
            UINT high = header->Constants;
            while (low < high) {
                middle = (high + low) / 2;
                if (!constants[middle].Name || constants[middle].Name >= Size) {
                    return NULL;
                }
                int order = CompareName((const char *)Data + constants[middle].Name, name, length);
                if (order == 0) {
                    break;
                }
                if (order < 0) {
                    low = middle + 1;
                } else {
                    high = middle;
                }
            }
            if (low == high) {
                return NULL;
            }
            const char *found = (const char *)Data + constants[middle].Name;
            while (middle && IsSameName(found, (const char *)Data + constants[middle - 1].Name)) {
                middle--;
            }
            if (middle >= NUMBER_HANDLE_LIMIT) {
                return NULL;
            }
            parent = (D3DXHANDLE)(middle + 1);
        } else {
            const ConstantInfo *constant;
            const ConstantType *type;
            if (FAILED(FindConstant(parent, &constant, &type, NULL))) {
                return NULL;
            }
            UINT count = type->StructMembers;
            if (type->StructMemberInfo + count * sizeof(ConstantMember) > Size) {
                return NULL;
            }
            const ConstantMember *members =
                (const ConstantMember *)(Data + type->StructMemberInfo);
            ConstantInfo place = *constant;
            UINT i;
            for (i = 0; i < count; i++) {
                if (!members[i].Name || members[i].Name >= Size || !members[i].TypeInfo
                    || members[i].TypeInfo + sizeof(ConstantType) > Size) {
                    return NULL;
                }
                type = (const ConstantType *)(Data + members[i].TypeInfo);
                UINT registers = CountRegisters(&place, type) * type->Elements;
                if (CompareName((const char *)Data + members[i].Name, name, length) == 0) {
                    place.Name = members[i].Name;
                    place.RegisterCount = (WORD)registers;
                    parent = AddEntry(&place, type);
                    break;
                }
                place.RegisterIndex += (WORD)registers;
            }
            if (i == count) {
                return NULL;
            }
        }
        name += length;
    }
}

// GetConstantElement: the handle of an element of an array.
D3DXHANDLE __stdcall CD3DXConstantTable::GetConstantElement(D3DXHANDLE handle, UINT index)
{
    const ConstantInfo *constant;
    const ConstantType *type;
    if (FAILED(FindConstant(handle, &constant, &type, NULL))) {
        return NULL;
    }
    if (index >= type->Elements) {
        return NULL;
    }
    UINT registers = CountRegisters(constant, type);
    ConstantInfo place = *constant;
    place.RegisterIndex += (WORD)(registers * index);
    place.RegisterCount = (WORD)registers;
    place.DefaultValue = 0;
    ConstantType element = *type;
    element.Elements = 1;
    return AddEntry(&place, &element);
}

// SetDefaults: sets every constant that has a value in the table to that value.
HRESULT __stdcall CD3DXConstantTable::SetDefaults(IDirect3DDevice9 *device)
{
    if (!device) {
        return D3DERR_INVALIDCALL;
    }
    const ConstantTableHeader *header;
    HRESULT result = GetHeader(&header);
    if (FAILED(result)) {
        return result;
    }
    BOOL bVertexShader;
    switch (header->Version & SHADER_KIND_MASK) {
    case SHADER_KIND_VERTEX:
        bVertexShader = 1;
        break;
    case SHADER_KIND_PIXEL:
        bVertexShader = 0;
        break;
    default:
        return D3DXERR_INVALIDDATA;
    }
    if (header->Constants) {
        if (header->ConstantInfo + header->Constants * sizeof(ConstantInfo) > Size) {
            return D3DXERR_INVALIDDATA;
        }
        const ConstantInfo *constants = (const ConstantInfo *)(Data + header->ConstantInfo);
        for (UINT i = 0; i < header->Constants; i++) {
            if (!constants[i].DefaultValue) {
                continue;
            }
            if (constants[i].RegisterSet == D3DXRS_FLOAT4) {
                if (bVertexShader) {
                    result = device->SetVertexShaderConstantF(constants[i].RegisterIndex,
                        (const FLOAT *)(Data + constants[i].DefaultValue),
                        constants[i].RegisterCount);
                    if (FAILED(result)) {
                        return result;
                    }
                } else {
                    result = device->SetPixelShaderConstantF(constants[i].RegisterIndex,
                        (const FLOAT *)(Data + constants[i].DefaultValue),
                        constants[i].RegisterCount);
                    if (FAILED(result)) {
                        return result;
                    }
                }
            } else if (constants[i].RegisterSet == D3DXRS_INT4 && bVertexShader) {
                result = device->SetVertexShaderConstantI(constants[i].RegisterIndex,
                    (const INT *)(Data + constants[i].DefaultValue),
                        constants[i].RegisterCount);
                if (FAILED(result)) {
                    return result;
                }
            } else if (constants[i].RegisterSet == D3DXRS_BOOL && bVertexShader) {
                result = device->SetVertexShaderConstantB(constants[i].RegisterIndex,
                    (const BOOL *)(Data + constants[i].DefaultValue),
                        constants[i].RegisterCount);
                if (FAILED(result)) {
                    return result;
                }
            } else {
                return D3DXERR_INVALIDDATA;
            }
        }
    }
    return S_OK;
}

// SetValue: sets a constant from as many bytes as it takes.
HRESULT __stdcall CD3DXConstantTable::SetValue(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const void *data, UINT size)
{
    ConstantValue shape;
    shape.Class = D3DXPC_STRUCT;
    shape.Type = D3DXPT_VOID;
    shape.Rows = 1;
    shape.Columns = size / sizeof(DWORD);
    shape.Elements = 1;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)data);
}

// SetBool: sets a constant to a truth value.
HRESULT __stdcall CD3DXConstantTable::SetBool(
    IDirect3DDevice9 *device, D3DXHANDLE constant, BOOL value)
{
    ConstantValue shape;
    shape.Class = D3DXPC_SCALAR;
    shape.Type = D3DXPT_BOOL;
    shape.Rows = 1;
    shape.Columns = 1;
    shape.Elements = 1;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)&value);
}

// SetBoolArray: sets a constant from truth values.
HRESULT __stdcall CD3DXConstantTable::SetBoolArray(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const BOOL *values, UINT count)
{
    ConstantValue shape;
    shape.Class = D3DXPC_SCALAR;
    shape.Type = D3DXPT_BOOL;
    shape.Rows = 1;
    shape.Columns = 1;
    shape.Elements = count;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)values);
}

// SetInt: sets a constant to a whole number.
HRESULT __stdcall CD3DXConstantTable::SetInt(
    IDirect3DDevice9 *device, D3DXHANDLE constant, INT value)
{
    ConstantValue shape;
    shape.Class = D3DXPC_SCALAR;
    shape.Type = D3DXPT_INT;
    shape.Rows = 1;
    shape.Columns = 1;
    shape.Elements = 1;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)&value);
}

// SetIntArray: sets a constant from whole numbers.
HRESULT __stdcall CD3DXConstantTable::SetIntArray(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const INT *values, UINT count)
{
    ConstantValue shape;
    shape.Class = D3DXPC_SCALAR;
    shape.Type = D3DXPT_INT;
    shape.Rows = 1;
    shape.Columns = 1;
    shape.Elements = count;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)values);
}

// SetFloat: sets a constant to a number.
HRESULT __stdcall CD3DXConstantTable::SetFloat(
    IDirect3DDevice9 *device, D3DXHANDLE constant, FLOAT value)
{
    ConstantValue shape;
    shape.Class = D3DXPC_SCALAR;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 1;
    shape.Columns = 1;
    shape.Elements = 1;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)&value);
}

// SetFloatArray: sets a constant from numbers.
HRESULT __stdcall CD3DXConstantTable::SetFloatArray(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const FLOAT *values, UINT count)
{
    ConstantValue shape;
    shape.Class = D3DXPC_SCALAR;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 1;
    shape.Columns = 1;
    shape.Elements = count;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)values);
}

// SetVector: sets a constant to a vector.
HRESULT __stdcall CD3DXConstantTable::SetVector(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXVECTOR4 *vector)
{
    ConstantValue shape;
    shape.Class = D3DXPC_VECTOR;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 1;
    shape.Columns = 4;
    shape.Elements = 1;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)vector);
}

// SetVectorArray: sets a constant from vectors.
HRESULT __stdcall CD3DXConstantTable::SetVectorArray(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXVECTOR4 *vectors, UINT count)
{
    ConstantValue shape;
    shape.Class = D3DXPC_VECTOR;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 1;
    shape.Columns = 4;
    shape.Elements = count;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)vectors);
}

// SetMatrix: sets a constant to a matrix.
HRESULT __stdcall CD3DXConstantTable::SetMatrix(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX *matrix)
{
    ConstantValue shape;
    shape.Class = D3DXPC_MATRIX_ROWS;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 4;
    shape.Columns = 4;
    shape.Elements = 1;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)matrix);
}

// SetMatrixArray: sets a constant from matrices.
HRESULT __stdcall CD3DXConstantTable::SetMatrixArray(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX *matrices, UINT count)
{
    ConstantValue shape;
    shape.Class = D3DXPC_MATRIX_ROWS;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 4;
    shape.Columns = 4;
    shape.Elements = count;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)matrices);
}

// SetMatrixPointerArray: sets a constant from the matrices behind pointers.
HRESULT __stdcall CD3DXConstantTable::SetMatrixPointerArray(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX **matrices, UINT count)
{
    ConstantValue shape;
    shape.Class = D3DXPC_MATRIX_ROWS;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 4;
    shape.Columns = 4;
    shape.Elements = count;
    return SetNumbers(device, constant, &shape, (const ConstantNumber **)matrices);
}

// SetMatrixTranspose: sets a constant to a transposed matrix.
HRESULT __stdcall CD3DXConstantTable::SetMatrixTranspose(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX *matrix)
{
    ConstantValue shape;
    shape.Class = D3DXPC_MATRIX_COLUMNS;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 4;
    shape.Columns = 4;
    shape.Elements = 1;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)matrix);
}

// SetMatrixTransposeArray: sets a constant from transposed matrices.
HRESULT __stdcall CD3DXConstantTable::SetMatrixTransposeArray(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX *matrices, UINT count)
{
    ConstantValue shape;
    shape.Class = D3DXPC_MATRIX_COLUMNS;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 4;
    shape.Columns = 4;
    shape.Elements = count;
    return SetNumbers(device, constant, &shape, (const ConstantNumber *)matrices);
}

// SetMatrixTransposePointerArray: sets a constant from the transposed matrices behind pointers.
HRESULT __stdcall CD3DXConstantTable::SetMatrixTransposePointerArray(
    IDirect3DDevice9 *device, D3DXHANDLE constant, const D3DXMATRIX **matrices, UINT count)
{
    ConstantValue shape;
    shape.Class = D3DXPC_MATRIX_COLUMNS;
    shape.Type = D3DXPT_FLOAT;
    shape.Rows = 4;
    shape.Columns = 4;
    shape.Elements = count;
    return SetNumbers(device, constant, &shape, (const ConstantNumber **)matrices);
}

// The constructor.
CD3DXConstantTable::CD3DXConstantTable()
{
    ReferenceCount = 1;
    Data = NULL;
    Size = 0;
    memset(Entries, 0, sizeof(Entries));
}

// Creates a table that has room for a number of bytes. Invented name.
HRESULT __stdcall D3DXCreateConstantTable(UINT size, ID3DXConstantTable **table)
{
    if (!table) {
        return D3DERR_INVALIDCALL;
    }
    CD3DXConstantTable *created = new CD3DXConstantTable;
    if (!created) {
        return E_OUTOFMEMORY;
    }
    if (size) {
        created->Data = new BYTE[size];
        if (!created->Data) {
            delete created;
            return E_OUTOFMEMORY;
        }
    }
    created->Size = size;
    *table = created;
    return S_OK;
}
