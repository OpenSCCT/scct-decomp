// versus_texture_iterator_link.cpp -- the iterator over all textures, linked in as context
//
// Never a unit of its own: the bodies give the link the conventions these have in retail
// (0xe2f60, 0xe2f80 and the destructor at 0x4a550).
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

template <class T> class TArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }

    T  *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class UClass;

class UObject {
public:
    virtual ~UObject();
    UBOOL IsA(UClass *SomeBase) const;

    static TArray<UObject *> GObjObjects;

    BYTE    unk_04[0x20];
    UClass *Class;
};

class UClass : public UObject {
public:
    UClass *SuperField;
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class UTexture : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static UClass PrivateStaticClass;
};

template <class T> class TObjectIterator {
public:
    TObjectIterator();
    ~TObjectIterator();
    TObjectIterator<T> &operator++();

protected:
    TArray<UObject *> *Objects;
    INT                Index;
};

// TObjectIterator<T>::TObjectIterator (0xe2f60, versus-texture-iterator-construct)
template <class T> __declspec(noinline) TObjectIterator<T>::TObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

// TObjectIterator<T>::operator++ (0xe2f80)
template <class T> TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
        && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
        ;
    return *this;
}

void IteratorDestroyed(INT);

// FAKEMATCH: the original destructor (0x4a550) is empty. This stand-in keeps the call and the
// caller's store of Index.
template <class T> __declspec(noinline) TObjectIterator<T>::~TObjectIterator()
{
    IteratorDestroyed(0);
    IteratorDestroyed(Index);
}

template class TObjectIterator<UTexture>;
