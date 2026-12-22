// versus_global_temp_clear.cpp -- UGlobalTempObjects::Destroy and Serialize
//
// The class keeps the addresses of global object pointers, so that it can clear those pointers
// when the objects they name go away.
#include "versus_script_object_types.h"
#include "versus_archive.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FObjectPointerArray : public TArray<UObject **> {
public:
    UObject **operator()(INT Index) const { return ((UObject ***)Data)[Index]; }
    void Clear()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

class UGlobalTempObjects : public UObject {
public:
    virtual ~UGlobalTempObjects();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);

    FObjectPointerArray GlobalObjectPtrs;
};

// UGlobalTempObjects::Destroy
void UGlobalTempObjects::Destroy()
{
    UObject::Destroy();
    for (INT i = 0; i < GlobalObjectPtrs.ArrayNum; i++)
        *GlobalObjectPtrs(i) = 0;
    GlobalObjectPtrs.Clear();
}

// UGlobalTempObjects::Serialize
void UGlobalTempObjects::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        for (INT i = 0; i < GlobalObjectPtrs.ArrayNum; i++)
            *GlobalObjectPtrs(i) = 0;
        GlobalObjectPtrs.Clear();
    }
}
