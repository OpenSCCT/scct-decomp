// containers.h -- the engine's dynamic arrays and strings
#ifndef CAMPAIGN_CORE_CONTAINERS_H
#define CAMPAIGN_CORE_CONTAINERS_H

#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "app_memory.h"
#include "archive.h"
#include "app_strings.h"
#include "memory_allocator.h"

class AABTObject;
class FArchive;
struct FName;
class UObject;
struct AnalogTrack;
struct FNameEntry;

// The library header <new> has the same function under the same guard.
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void *operator new(unsigned int, void *Place) { return Place; }
#endif

// Names the constructors that leave an object as it is. The name of the constant is invented.
enum ENoInit { E_NoInit };

// The tag of an array's allocations: it names the element type where the original told the program its
// name. The texts are the binary's, the name of the template is invented.
template<class T> struct TArrayTag { static const TCHAR *Text() { return L"FArray"; } };
#define DECLARE_ARRAY_TAG(Type, Name) \
    template<> struct TArrayTag<Type> { static const TCHAR *Text() { return Name; } };
DECLARE_ARRAY_TAG(BYTE, L"FArray::BYTE")
DECLARE_ARRAY_TAG(_WORD, L"FArray::_WORD")
DECLARE_ARRAY_TAG(INT, L"FArray::INT")
DECLARE_ARRAY_TAG(DWORD, L"FArray::DWORD")
DECLARE_ARRAY_TAG(unsigned __int64, L"FArray::QWORD")
DECLARE_ARRAY_TAG(ANSICHAR, L"FArray::ANSICHAR")
DECLARE_ARRAY_TAG(FVector, L"FArray::FVector")
DECLARE_ARRAY_TAG(FName, L"FArray::FName")
DECLARE_ARRAY_TAG(FNameEntry *, L"FArray::FNameEntry*")
DECLARE_ARRAY_TAG(UObject *, L"FArray::UObject*")
DECLARE_ARRAY_TAG(AABTObject *, L"FArray::AABTObject*")
DECLARE_ARRAY_TAG(AnalogTrack, L"FArray::AnalogTrack")

// The storage of an array of T. Every function takes the element size, although each element type has
// functions of its own: retail keeps 422 copies of Remove that differ in the tag alone or not at all.
// The name of the template is invented.
template<class T> class TArrayStorage {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    TArrayStorage() : Data(0), ArrayNum(0), ArrayMax(0) {}
    TArrayStorage(ENoInit) {}
    TArrayStorage(INT InNum, INT ElementSize) : Data(0), ArrayNum(InNum), ArrayMax(InNum) { Resize(ElementSize); }
    ~TArrayStorage()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }

    INT Num() const { return ArrayNum; }
    void Resize(INT ElementSize)
    {
        Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, TArrayTag<T>::Text());
    }
    void Realloc(INT ElementSize);
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count)
    {
        INT Index = Add(Count, ElementSize);
        appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
        return Index;
    }
    void Insert(INT Index, INT Count, INT ElementSize)
    {
        INT OldNum = Add(Count, ElementSize);
        appMemmove((BYTE *)Data + (Index + Count) * ElementSize, (BYTE *)Data + Index * ElementSize,
                   (OldNum - Index) * ElementSize);
    }
    void InsertZeroed(INT Index, INT Count, INT ElementSize)            // in line in 0x357c40
    {
        Insert(Index, Count, ElementSize);
        appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    }
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack = 0)
    {
        ArrayNum = 0;
        ArrayMax = Slack;
        Realloc(ElementSize);
    }
    void Shrink(INT ElementSize)
    {
        if (ArrayMax != ArrayNum) {
            ArrayMax = ArrayNum;
            Realloc(ElementSize);
        }
    }
};

// Not inline: retail keeps a copy for every element type. Resize, whose name is invented, is put in line.
template<class T> void TArrayStorage<T>::Realloc(INT ElementSize)
{
    Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, TArrayTag<T>::Text());
}

template<class T> INT TArrayStorage<T>::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    ArrayNum += Count;
    if (ArrayNum > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 2;
        Resize(ElementSize);
    }
    return Index;
}

template<class T> void TArrayStorage<T>::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        appMemmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                   (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            Resize(ElementSize);
        }
    }
}

// An array whose element type the code does not know, as the script machine handles them.
class FArray : public TArrayStorage<void> {
public:
    FArray() {}
    void InsertZeroed(INT Index, INT Count, INT ElementSize);       // 0x3f7740
};

// A dynamic array of T.
template<class T> class TArray : public TArrayStorage<T> {
public:
    TArray() {}
    TArray(ENoInit) : TArrayStorage<T>(E_NoInit) {}
    TArray(INT InNum) : TArrayStorage<T>(InNum, sizeof(T)) {}
    TArray(const TArray &Other) : TArrayStorage<T>(Other.ArrayNum, sizeof(T))
    {
        ArrayNum = 0;
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) T(Other(i));
    }
    ~TArray() { Remove(0, ArrayNum); }
    TArray &operator=(const TArray &Other)
    {
        if (this != &Other) {
            Empty(Other.ArrayNum);
            for (INT i = 0; i < Other.ArrayNum; i++)
                new (*this) T(Other(i));
        }
        return *this;
    }
    // Appends Other to this array itself.
    TArray &operator+(const TArray &Other)
    {
        if (this != &Other) {
            for (INT i = 0; i < Other.ArrayNum; i++)
                new (*this) T(Other(i));
        }
        return *this;
    }
    TArray &operator+=(const TArray &Other)
    {
        if (this != &Other)
            *this = *this + Other;
        return *this;
    }

    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
    T &Last(INT Count = 0) { return ((T *)Data)[ArrayNum - Count - 1]; }
    T Pop()
    {
        T Result = ((T *)Data)[ArrayNum - 1];
        Remove(ArrayNum - 1);
        return Result;
    }
    UBOOL IsValidIndex(INT Index) const { return Index >= 0 && Index < ArrayNum; }

    // These change the number of elements and construct nothing.
    INT Add(INT Count = 1) { return TArrayStorage<T>::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return TArrayStorage<T>::AddZeroed(sizeof(T), Count); }
    void CountBytes(FArchive &Ar) { Ar.CountBytes(ArrayNum * sizeof(T), ArrayMax * sizeof(T)); }
    void Insert(INT Index, INT Count = 1) { TArrayStorage<T>::Insert(Index, Count, sizeof(T)); }
    void InsertZeroed(INT Index, INT Count = 1) { TArrayStorage<T>::InsertZeroed(Index, Count, sizeof(T)); }

    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        TArrayStorage<T>::Remove(Index, Count, sizeof(T));
    }
    void Empty(INT Slack = 0);
    // Ends all elements and keeps the memory; the name is invented.
    void Reset()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        ArrayNum = 0;
    }
    void Shrink() { TArrayStorage<T>::Shrink(sizeof(T)); }

    INT AddItem(const T &Item);
    INT AddUniqueItem(const T &Item)
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return Index;
        INT NewIndex = Add();                           // its own copy of AddItem: 0x1ad70
        (*this)(NewIndex) = Item;
        return NewIndex;
    }
    INT RemoveItem(const T &Item)
    {
        INT OldNum = ArrayNum;
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                Remove(Index--);
        return OldNum - ArrayNum;
    }
    // Whether Item is in the array; Index receives the position of its first copy.
    UBOOL FindItem(const T &Item, INT &Index) const
    {
        for (Index = 0; Index < ArrayNum; Index++)
            if (((T *)Data)[Index] == Item)
                return 1;
        return 0;
    }
    INT FindItemIndex(const T &Item) const
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return Index;
        return -1;
    }
};

template<class T> INT TArray<T>::AddItem(const T &Item)
{
    INT Index = Add();
    (*this)(Index) = Item;
    return Index;
}

// Not inline: retail keeps a copy for every element type.
template<class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    TArrayStorage<T>::Empty(sizeof(T), Slack);
}

// An array that keeps no capacity: every change of its size allocates. The name FSArray comes from the engine's
// error texts and the tag of its allocations.
class FSArray {
public:
    void *Data;
    INT ArrayNum;

    FSArray() : Data(0), ArrayNum(0) {}
    FSArray(ENoInit) {}
    ~FSArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = 0;
    }

    INT Num() const { return ArrayNum; }
    void Realloc(INT ElementSize);                          // 0x3cb3c0
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x3cb3f0
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        ArrayNum += Count;
        Realloc(ElementSize);
        return Index;
    }
    INT AddZeroed(INT ElementSize, INT Count)
    {
        INT Index = Add(Count, ElementSize);
        appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
        return Index;
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
    }
};

// An array of T without capacity.
template<class T> class TSArray : public FSArray {
public:
    TSArray() {}
    TSArray(ENoInit) : FSArray(E_NoInit) {}
    ~TSArray() { Remove(0, ArrayNum); }

    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FSArray::Remove(Index, Count, sizeof(T));
    }
    using FSArray::Empty;
    void Empty(INT Slack);                  // the parameter is not used
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((T *)Data)[i]; }
    INT Add(INT Count = 1) { return FSArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FSArray::AddZeroed(sizeof(T), Count); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    UBOOL FindItem(const T &Item, INT &Index) const         // 0x136d80
    {
        for (Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return 1;
        return 0;
    }
    INT FindItemIndex(const T &Item) const                  // 0xd76f0
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return Index;
        return -1;
    }
};

template<class T> void TSArray<T>::Empty(INT)
{
    ArrayNum = 0;
    if (Data)
        GMalloc->Free(Data);
    Data = 0;
}

// Constructs an element at the end of an array. The one for TArray is not inline in retail.
template<class T> inline void *operator new(unsigned int, TSArray<T> &Array)
{
    INT Index = Array.FSArray::Add(1, sizeof(T));
    return &Array(Index);
}
template<class T> void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.TArrayStorage<T>::Add(1, sizeof(T));
    return &Array(Index);
}

// An array member that the class defaults have already filled when the constructor runs.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() : TArray<T>(E_NoInit) {}
    TArrayNoInit &operator=(const TArrayNoInit &Other)
    {
        TArray<T>::operator=(Other);
        return *this;
    }
};

// What the editor uses to undo changes. The names are invented; the game leaves GUndoBuffer empty.
typedef void (*ElementSerializer)(FArchive &Ar, void *Element);
typedef void (*ElementDestructor)(void *Element);

class FUndoBuffer {
public:
    virtual void SaveObject(UObject *Object);                       // 0
    // Change is 1 for new elements, 0 for changed ones and -1 for elements that go away.
    virtual void SaveArray(UObject *Owner, FArray *Array, INT Index, INT Count, INT Change, INT ElementSize,
                           ElementSerializer Serializer, ElementDestructor Destructor);     // 1
};

extern FUndoBuffer *GUndoBuffer;        // 0x11230560

// An array that knows the object it belongs to, so that the editor can undo its changes.
template<class T> class TTransArray : public TArray<T> {
public:
    UObject *Owner;

    TTransArray(UObject *InOwner, INT InNum = 0) : TArray<T>(InNum), Owner(InOwner) {}

    INT Add(INT Count = 1);
    void Empty(INT Slack = 0);
    // Tells the undo buffer that an element is about to change.
    void ModifyItem(INT Index)
    {
        if (GUndoBuffer)
            GUndoBuffer->SaveArray(Owner, (FArray *)this, Index, 1, 0, sizeof(T), SerializeItem, DestructItem);
    }
    void Remove(INT Index, INT Count = 1)
    {
        if (GUndoBuffer)
            GUndoBuffer->SaveArray(Owner, (FArray *)this, Index, Count, -1, sizeof(T), SerializeItem, DestructItem);
        TArray<T>::Remove(Index, Count);
    }

private:
    static void SerializeItem(FArchive &Ar, void *Element) { Ar << *(T *)Element; }
    static void DestructItem(void *Element) { ((T *)Element)->~T(); }
};

template<class T> INT TTransArray<T>::Add(INT Count)
{
    INT Index = TArray<T>::Add(Count);
    if (GUndoBuffer)
        GUndoBuffer->SaveArray(Owner, (FArray *)this, Index, Count, 1, sizeof(T), SerializeItem, DestructItem);
    return Index;
}

template<class T> void TTransArray<T>::Empty(INT Slack)
{
    if (GUndoBuffer)
        GUndoBuffer->SaveArray(Owner, (FArray *)this, 0, ArrayNum, -1, sizeof(T), SerializeItem, DestructItem);
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    TArrayStorage<T>::Empty(sizeof(T), Slack);
}

// A dynamic string: an array of characters that includes the terminating zero.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(ENoInit) : TArray<TCHAR>(E_NoInit) {}
    FString(const FString &Other) : TArray<TCHAR>(Other.ArrayNum)       // 0xb9a0
    {
        if (ArrayNum)
            appMemcpy(Data, Other.Data, ArrayNum * sizeof(TCHAR));
    }
    FString(const TCHAR *In);                                           // 0xba00, always a call
    // From numbers. The texts are left out of this build: every one of them gives an empty string. A script native
    // uses the form for INT. The other types stand in the order of the functions and are not proved.
    explicit FString(BYTE Value, INT Digits);                           // 0x3ce400
    explicit FString(signed char Value, INT Digits);                    // 0x3ce410
    explicit FString(_WORD Value, INT Digits);                          // 0x3ce420
    explicit FString(short Value, INT Digits);                          // 0x3ce430
    explicit FString(INT Value, INT Digits = 1);                        // 0x3ce440
    explicit FString(DWORD Value, INT Digits);                          // 0x3ce450
    explicit FString(FLOAT Value, INT Digits, INT RightDigits, INT Option4);    // 0x3ce460, four words
    explicit FString(DOUBLE Value, INT Digits, INT RightDigits, INT Option4);   // 0x3ce470, five words
    FString(INT InCount, const TCHAR *InSrc) : TArray<TCHAR>(InCount ? InCount + 1 : 0)
    {
        if (ArrayNum)
            appStrncpy(&(*this)(0), InSrc, InCount + 1);
    }
    ~FString() { Empty(); }                                             // 0xba70
    FString &operator=(const TCHAR *Other)
    {
        if (&(*this)(0) != Other) {
            ArrayNum = ArrayMax = *Other ? appStrlen(Other) + 1 : 0;
            Resize(sizeof(TCHAR));
            if (ArrayNum)
                appMemcpy(&(*this)(0), Other, ArrayNum * sizeof(TCHAR));
        }
        return *this;
    }
    FString &operator=(const FString &Other)
    {
        if (this != &Other) {
            ArrayNum = ArrayMax = Other.Num();
            Resize(sizeof(TCHAR));
            if (ArrayNum)
                appMemcpy(&(*this)(0), *Other, ArrayNum * sizeof(TCHAR));
        }
        return *this;
    }

    void Empty()
    {
        ArrayNum = 0;
        ArrayMax = 0;
        Resize(sizeof(TCHAR));
    }
    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }

    UBOOL operator==(const TCHAR *Other) const { return appStricmp(**this, Other) == 0; }
    UBOOL operator==(const FString &Other) const { return appStricmp(**this, *Other) == 0; }
    UBOOL operator!=(const TCHAR *Other) const { return appStricmp(**this, Other) != 0; }
    UBOOL operator!=(const FString &Other) const { return appStricmp(**this, *Other) != 0; }

    FString &operator+=(const TCHAR *Str);
    FString &operator+=(const FString &Str) { return operator+=(*Str); }
    FString operator+(const TCHAR *Str) const;
    FString operator+(const FString &Str) const;
    // Joins of two parts of a path, with one backslash between them.
    FString &operator*=(const TCHAR *Str);                      // 0x1c190
    FString operator*(const TCHAR *Str) const;                  // 0x1c110
    FString operator*(const FString &Str) const;                // 0x1c1d0

    FString Caps() const;                                   // 0x1d6950
    FString Locs() const;                                   // 0x22a890
    void SplitInto(const TCHAR *Separator, TArray<FString> *Parts) const;   // 0x1cfc20, name invented: cuts it into parts
    FString Replace(const TCHAR *Match, const TCHAR *Replacement) const;    // 0x178090, name invented
    FString Left(INT Count) const { return FString(Clamp(Count, 0, Len()), **this); }
    FString Right(INT Count) const { return FString(**this + Len() - Clamp(Count, 0, Len())); }
    FString Mid(INT Start, INT Count = 0x7fffffff) const;   // 0xc960
    INT InStr(const TCHAR *SubStr, UBOOL Right = 0) const;  // 0x7d10
    // Cuts this string at InStr. Returns 0 when InStr does not occur.
    UBOOL Split(const FString &InStr, FString *LeftPart, FString *RightPart, UBOOL bFromRight = 0) const;  // 0xc9d0
    FString LeftPad(INT Count) const;                       // 0x3ce740
    FString RightPad(INT Count) const;                      // 0x3ce830
    static FString Chr(TCHAR Ch);                           // 0x3ce710
    static FString Printf(const TCHAR *Fmt, ...);           // 0x3ce920
};

// A string member that the class defaults have already filled when the constructor runs.
class FStringNoInit : public FString {
public:
    FStringNoInit() : FString(E_NoInit) {}
    FStringNoInit &operator=(const TCHAR *Other)
    {
        FString::operator=(Other);
        return *this;
    }
    FStringNoInit &operator=(const FString &Other)
    {
        FString::operator=(Other);
        return *this;
    }
};

#endif // CAMPAIGN_CORE_CONTAINERS_H
