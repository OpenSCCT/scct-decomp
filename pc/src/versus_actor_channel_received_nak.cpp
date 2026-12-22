// versus_actor_channel_received_nak.cpp -- resending what a lost packet carried
//
// UActorChannel::ReceivedNak (0xe08a0), vtable slot 24, marks every property that was last sent
// in the lost packet as dirty again.
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

extern const TCHAR FArrayAddTag[];      // L"FArray::Add"
extern const TCHAR FArrayTag[];         // L"FArray"

class FArray {
public:
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, FArrayAddTag);
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, FArrayTag);
        }
        return Index;
    }

protected:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT AddUniqueItem(const T &Item);
};

// TArray<T>::AddUniqueItem, 0xc9bb0
template <class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    INT Index;
    for (Index = 0; Index < Num(); Index++)
        if ((*this)(Index) == Item)
            return Index;
    Index = Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}

// The packet that last carried a property.
struct FPropertyRetirement {
    INT  InPacketId;
    INT  OutPacketId;
    BYTE Reliable;
};

class FClassNetCache;

class UChannel {
public:
    virtual ~UChannel();
    void ReceivedNak(INT NakPacketId);

    BYTE unk_04[0x54];
};

class UActorChannel : public UChannel {
public:
    void ReceivedNak(INT NakPacketId);

    BYTE                        unk_58[0x60 - 0x58];
    FClassNetCache             *ActorClassCache;
    BYTE                        unk_64[0x7d - 0x64];
    BYTE                        bActorMustStayDirty;
    BYTE                        unk_7e[0x80 - 0x7e];
    TArray<INT>                 Dirty;
    BYTE                        unk_8c[0x98 - 0x8c];
    TArray<FPropertyRetirement> Retirement;
};

// UActorChannel::ReceivedNak
void UActorChannel::ReceivedNak(INT NakPacketId)
{
    UChannel::ReceivedNak(NakPacketId);
    if (ActorClassCache) {
        for (INT i = Retirement.Num() - 1; i >= 0; i--)
            if (Retirement(i).OutPacketId == NakPacketId && !Retirement(i).Reliable)
                Dirty.AddUniqueItem(i);
        bActorMustStayDirty = 1;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ActorChannelNak(UActorChannel *Channel, UActorChannel *Other, INT PacketId)
{
    void (UActorChannel::*Function)(INT) = &UActorChannel::ReceivedNak;
    Escape(*(void **)&Function);
    Escape(&GMalloc);
    Channel->ReceivedNak(PacketId);
    Other->ReceivedNak(PacketId + 1);
}
