// versus_object_end_load.cpp -- the end of a nested object load
//
// UObject::BeginLoad and EndLoad nest through one counter; the outermost EndLoad finishes every
// object that was queued while loading. Offsets come from the retail code at 0x1b510.

typedef int INT;
typedef unsigned long DWORD;
typedef unsigned short TCHAR;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

void appMemcpy(void *Dest, const void *Src, INT Count);

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    // Appends a copy of another array's elements.
    void Append(const TArray &Other)
    {
        INT Count = Other.ArrayNum;
        INT Index = FArray::Add(Count, sizeof(T));
        appMemcpy((T *)Data + Index, Other.Data, Count * sizeof(T));
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

class UObject;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void Preload(UObject *Object);
};

struct FObjectImport {
    unsigned char unk_0[0x10];
    UObject *XObject;
    INT unk_14;
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UObject();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void PostLoad();

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    class ULinkerLoad *Linker;
    INT LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    INT Name;
    class UClass *Class;

    static void EndLoad();

    static INT GObjBeginLoadCount;
    static INT GImportCount;
    static TArray<UObject *> GObjLoaded;
    static TArray<ULinkerLoad *> GObjLoaders;
};

class ULinkerLoad : public UObject {
public:
    unsigned char unk_28[0x78 - 0x28];
    TArray<FObjectImport> ImportMap;
    unsigned char unk_84[0xa4 - 0x84];
    FArchive Loader;
};

// UObject::EndLoad
void UObject::EndLoad()
{
    if (--GObjBeginLoadCount == 0) {
        try {
            TArray<UObject *> ObjLoaded;
            while (GObjLoaded.Num()) {
                ObjLoaded.Append(GObjLoaded);
                GObjLoaded.Empty();
                INT i;
                for (i = 0; i < ObjLoaded.Num(); i++) {
                    UObject *Obj = ObjLoaded(i);
                    if (Obj->ObjectFlags & 0x200)
                        Obj->Linker->Loader.Preload(Obj);
                }
                if (GObjLoaded.Num())
                    continue;
                for (i = 0; i < ObjLoaded.Num(); i++) {
                    UObject *Obj = ObjLoaded(i);
                    if (Obj->ObjectFlags & 0x01000000) {
                        Obj->ObjectFlags &= ~0x21000000;
                        Obj->PostLoad();
                    }
                }
            }
            if (GImportCount) {
                for (INT i = 0; i < GObjLoaders.Num(); i++)
                    for (INT j = 0; j < GObjLoaders(i)->ImportMap.Num(); j++) {
                        FObjectImport &Import = GObjLoaders(i)->ImportMap(j);
                        if (Import.XObject && !(Import.XObject->ObjectFlags & 0x04000000))
                            Import.XObject = 0;
                    }
            }
            GImportCount = 0;
        } catch (TCHAR *Error) {
        }
    }
}

