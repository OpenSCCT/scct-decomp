// string_list_copy.cpp -- the copy of a list of strings
//
// In retail this constructor calls Resize and the copy constructor of FString. A file that sees their bodies expands
// them, so the classes stand here once more with declarations in the places of those bodies.
#include "../../unreal_types.h"

// VIEW: part of TArrayStorage, to be joined with containers.h
template<class T> class TArrayStorage {
public:
    T *Data;                    // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08

    TArrayStorage(INT InNum, INT ElementSize) : Data(0), ArrayNum(InNum), ArrayMax(InNum) { Resize(ElementSize); }
    ~TArrayStorage();
    void Resize(INT ElementSize);                                       // 0x9660
    INT Add(INT Count, INT ElementSize);                                // 0xd4a0
};

// VIEW: part of TArray, to be joined with containers.h
template<class T> class TArray : public TArrayStorage<T> {
public:
    // TArray<FString>::TArray: copies each string of another list. The name is that of containers.h.
    TArray(const TArray &Other) : TArrayStorage<T>(Other.ArrayNum, sizeof(T))
    {
        ArrayNum = 0;
        for (INT i = 0; i < Other.ArrayNum; i++)
            new(*this) T(Other(i));
    }
    T &operator()(INT i) { return Data[i]; }
    const T &operator()(INT i) const { return Data[i]; }
};

template<class T> void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.Add(1, sizeof(T));
    return &Array(Index);
}

// VIEW: part of FString, to be joined with containers.h
class FString {
public:
    FString(const FString &Other);                                      // 0xb9a0
    ~FString();                                                         // 0xba70

    TCHAR *Data;                // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08
};

template TArray<FString>::TArray(const TArray<FString> &Other);
