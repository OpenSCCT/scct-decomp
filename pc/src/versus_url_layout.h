// versus_url_layout.h -- FURL and the array and string classes it is made of
#ifndef VERSUS_URL_LAYOUT_H
#define VERSUS_URL_LAYOUT_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned short TCHAR;

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) int __cdecl _wcsnicmp(const TCHAR *A, const TCHAR *B, unsigned int Count);
}

inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Add(INT Count, INT ElementSize);
    INT Num() const { return ArrayNum; }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((const T *)Data)[Index]; }
    T *AddItem() { INT Index = Add(1, sizeof(T)); return &(*this)(Index); }
};

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    FString &operator+=(const TCHAR *Str);
    UBOOL operator!=(const FString &Other) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);

    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

// Members as the reader and writer of a URL use them; names from the exported FURL symbols.
class FURL {
public:
    FString Protocol;
    FString Host;
    INT Port;
    FString Map;
    TArray<FString> Op;
    FString Portal;
    INT Valid;

    static FString DefaultProtocol;
    static FString DefaultHost;
    static INT DefaultPort;

    FString String(UBOOL bFullyQualified) const;
    void AddOption(const TCHAR *Str);
};

#endif // VERSUS_URL_LAYOUT_H
