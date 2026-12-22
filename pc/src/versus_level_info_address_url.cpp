// versus_level_info_address_url.cpp -- ALevelInfo::execGetAddressURL (Versus)
//
// The native's name comes from the Engine registration table, member offsets from its bytes.

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;

#define RESULT_DECL void *const Result

extern TCHAR AddressUrlFormat[];            // 0x10c479d8, L"%s:%i", kept in writable data

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;

    ~FString();
    FString &operator=(const FString &Other);
    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }

    static FString __cdecl Printf(const TCHAR *Format, ...);
};

struct FFrame {
    void *VTable;
    void *Node;
    void *Object;
    BYTE *Code;
};

#define P_FINISH Stack.Code++

struct FURL {
    FString Protocol;
    FString Host;
    INT Port;
};

class ULevel {
public:
    BYTE unk_0[0xf4];
    FURL URL;                               // +0xf4
};

class ALevelInfo {
public:
    BYTE unk_0[0x1a4];
    ULevel *XLevel;                         // +0x1a4

    void execGetAddressURL(FFrame &Stack, RESULT_DECL);
};

// ALevelInfo::execGetAddressURL
void ALevelInfo::execGetAddressURL(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = FString::Printf(AddressUrlFormat, *XLevel->URL.Host, XLevel->URL.Port);
}
