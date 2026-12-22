// versus_package_file_search_link.cpp -- copying a list of strings, linked in as context
//
// The linker gave the assignment its convention: the target in eax and the source in edi. noinline
// stands for the callers this link does not have. Frozen: the unit of
// versus_package_file_search.cpp depends on this file.
#include "versus_array_storage.h"

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.Data) + Index * Size;
}

template <class T> class TArray : public FArray {
public:
    TArray &operator=(const TArray &Other);
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
    void Empty(INT Slack);
};

class FString : public TArray<TCHAR> {
public:
    FString(const FString &Other);
    ~FString();
};

void __cdecl appMemcpy(void *Dest, const void *Source, INT Count);

// FString::FString(const FString &)
__declspec(noinline) FString::FString(const FString &Other)
{
    ArrayMax = ArrayNum = Other.ArrayNum;
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"Farray::protectedcstor");
    if (ArrayNum)
        appMemcpy(Data, Other.Data, ArrayNum * sizeof(TCHAR));
}

// TArray<FString>::Empty
template <> __declspec(noinline) void TArray<FString>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        static_cast<FString *>(Data)[i].~FString();
    FArray::Empty(sizeof(FString), Slack);
}

// TArray<FString>::operator=
template <> __declspec(noinline)
TArray<FString> &TArray<FString>::operator=(const TArray<FString> &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) FString(Other(i));
    }
    return *this;
}
