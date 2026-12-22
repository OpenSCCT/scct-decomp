// versus_object_table_place.cpp -- the table of all objects and a place in it
//
// The function and class names are invented from their use in the object iterators.
typedef int INT;

class UObject;

template <class T> class TArray {
public:
    T  *Data;
    INT ArrayNum;
    INT ArrayMax;
};
extern TArray<UObject *> GObjObjects;

// GetObjectArray
__declspec(noinline) TArray<UObject *> *GetObjectArray()
{
    return &GObjObjects;
}

class FObjectIteratorBase {
public:
    void Init(TArray<UObject *> *InObjects, INT InIndex);

    TArray<UObject *> *Objects;
    INT                Index;
};

// FObjectIteratorBase::Init
__declspec(noinline) void FObjectIteratorBase::Init(TArray<UObject *> *InObjects, INT InIndex)
{
    Objects = InObjects;
    Index = InIndex;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Place(TArray<UObject *> *Other)
{
    FObjectIteratorBase It;
    It.Init(GetObjectArray(), -1);
    Escape(&It);
    It.Init(Other, Other->ArrayNum);
    Escape(&It);
    Escape(GetObjectArray());
}
