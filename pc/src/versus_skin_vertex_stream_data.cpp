// versus_skin_vertex_stream_data.cpp -- how a skinned mesh's vertex stream hands out its vertices
//
// The class carries no name in the executable; its vtable is at 0x10c0a020. FSkinVertexStream, the
// member names and the two instance virtuals are invented from what the code does. The stream's
// virtuals have the names the other vertex streams of these sources use for the same slots.
typedef int INT;
typedef unsigned __int64 QWORD;
typedef float FLOAT;

void appMemcpy(void *Dest, const void *Src, INT Count);     // 0x40a0

template <class T> class TArray {
public:
    INT Num() const { return ArrayNum; }
    T *GetData() { return Data; }
    T &operator()(INT Index) { return Data[Index]; }

private:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

struct FVector {
    FLOAT X, Y, Z;
};

struct FSkinVertex {
    FVector Position;
    FVector Normal;
    FLOAT U, V;
};

struct FVertexComponent;
class UMesh;

// The instance's virtual functions up to the two the stream calls.
class USkeletalMeshInstance {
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
    virtual UMesh *GetMesh();                               // +0x80
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void SkinVertices(FSkinVertex *Dest);           // +0x130, 0xb8830
    virtual INT GetVertexCount();                           // +0x134, 0xb8800
};

class FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT VirtualSlot4();
    virtual INT VirtualSlot5();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

#pragma pack(push, 4)
class FSkinVertexStream : public FVertexStream {
public:
    virtual INT GetSize();
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    INT unk_4;
    USkeletalMeshInstance *Instance;                        // 0x08
    QWORD CacheId;                                          // 0x0c
    INT Revision;                                           // 0x14
    INT unk_18;
    INT bSkinOnDemand;                                      // 0x1c, skin into the buffer itself
    TArray<FSkinVertex> Vertices;                           // 0x20
};
#pragma pack(pop)

// FSkinVertexStream::GetStreamData
void FSkinVertexStream::GetStreamData(void *Dest)
{
    if (bSkinOnDemand && Instance) {
        Instance->SkinVertices((FSkinVertex *)Dest);
    } else {
        appMemcpy(Dest, Vertices.GetData(), Vertices.Num() * sizeof(FSkinVertex));
    }
}

// FSkinVertexStream::GetRawStreamData
void FSkinVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    if (bSkinOnDemand) {
        *Dest = 0;
    } else {
        *Dest = &Vertices(FirstVertex);
    }
}

// FSkinVertexStream::GetSize
INT FSkinVertexStream::GetSize()
{
    if (bSkinOnDemand) {
        return Instance->GetVertexCount() * sizeof(FSkinVertex);
    }
    return Vertices.Num() * sizeof(FSkinVertex);
}
