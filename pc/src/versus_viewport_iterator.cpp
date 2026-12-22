// versus_viewport_iterator.cpp -- TObjectIterator<UViewport>'s constructor (0x60280)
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

class UViewport : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static UClass PrivateStaticClass;
};

// Visits every live object of class T.
template <class T> class TObjectIterator {
public:
    TObjectIterator();
    TObjectIterator<T> &operator++();

protected:
    TArray<UObject *> *Objects;
    INT                Index;
};

// TObjectIterator<T>::TObjectIterator
template <class T> __declspec(noinline) TObjectIterator<T>::TObjectIterator()
    : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

// TObjectIterator<T>::operator++, 0x602a0
template <class T> __declspec(noinline) TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
        && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
        ;
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ViewportIterator()
{
    TObjectIterator<UViewport> First;
    TObjectIterator<UViewport> Second;
    ++First;
    ++Second;
    Escape(&First);
    Escape(&Second);
}
