#ifndef VERSUS_OBJECT_NAME_REGISTRY_H
#define VERSUS_OBJECT_NAME_REGISTRY_H

#include "../core/name.h"
#include "../build.h"
#include "../core/memory_allocator.h"


extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) INT __cdecl wcscmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);                         // 0x109044e0
    void Remove(INT Index, INT Count, INT ElementSize);          // 0x109119c0
};

template<class T> class TArray : public FArray
{
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    void Shrink()
    {
        if (ArrayMax != ArrayNum) {
            ArrayMax = ArrayNum;
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
    }
    // Inline growth used by FName::Hardcode (inlined in retail).
    INT AddInline(INT Count)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (Data == 0)
                Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
        return Index;
    }
};

#include "../core/name_table.h"

#include "../core/name.h"

FNameEntry *AllocateNameEntry(const TCHAR *Name, DWORD Index, DWORD Flags, FNameEntry *HashNext);

#endif
