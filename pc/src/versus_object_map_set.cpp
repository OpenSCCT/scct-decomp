// versus_object_map_set.cpp -- stores a value for an object in a hash map

typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;

enum { INDEX_NONE = -1 };

class UObject {
public:
    virtual ~UObject();
    INT GetIndex() const { return Index; }

private:
    INT Index;
};

inline DWORD GetTypeHash(const UObject *Object)
{
    return Object ? Object->GetIndex() : 0;
}

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// The map's value: two words whose meaning is not known.
struct FUnnamedValue_1f940 {
    INT A;
    INT B;
};

struct TPair {
    INT HashNext;
    UObject *Key;
    FUnnamedValue_1f940 Value;
};

// The map from objects to values, an instantiation of the engine's hash map.
class TObjectMap {
public:
    FUnnamedValue_1f940 &Add(UObject *const &InKey, const FUnnamedValue_1f940 &InValue);
    FUnnamedValue_1f940 *Find(UObject *const &InKey);
    FUnnamedValue_1f940 &Set(UObject *const &InKey, const FUnnamedValue_1f940 &InValue);

private:
    TPair &GetPair(INT Index) { return ((TPair *)Pairs.Data)[Index]; }

    FArray Pairs;
    INT *Hash;
    INT HashCount;
};

// TMap::Set
FUnnamedValue_1f940 &TObjectMap::Set(UObject *const &InKey, const FUnnamedValue_1f940 &InValue)
{
    INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)];
    while (i != INDEX_NONE) {
        TPair &Pair = GetPair(i);
        if (Pair.Key == InKey) {
            Pair.Value = InValue;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return Add(InKey, InValue);
}

// Scaffolding for the link, not part of the unit. Retail's one caller is the archive at 0x185a0,
// which records the first path to each object it meets.
class FReferenceArchive {
public:
    virtual FReferenceArchive &Visit(UObject *&Object);

    INT unk_4[14];
    BYTE unk_3c[4];
    TObjectMap *Map;
    INT Depth;
    UObject *Parent;
};

FReferenceArchive &FReferenceArchive::Visit(UObject *&InObject)
{
    UObject *Object = InObject;
    if (Object) {
        FUnnamedValue_1f940 *Known = Map->Find(Object);
        if (!Known || Depth < Known->A) {
            FUnnamedValue_1f940 Value;
            Value.A = Depth;
            Value.B = (INT)Parent;
            Map->Set(Object, Value);
        }
    }
    return *this;
}

void Escape(void *);
void Driver_MapSet()
{
    Escape(new FReferenceArchive);
}
