// versus_ubi_client_open_connection.cpp -- the ubi.com client's own network driver
//
// The address queries leave through this driver's socket until the game has a driver of its own.
// The client's class is laid out in versus_ubi_client.h, whose engine declarations cannot be
// combined with those of versus_core_objects.h. Class and member names of the client are ours.
#include "versus_core_objects.h"

enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

// Guessed from the class they load: the package and the name of the configured driver.
#define NAME_NetDriverPackage ((EName)0x19)
#define NAME_NetDriverClass ((EName)0xd1)

class FURL {
public:
    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);
    ~FURL();

    FString Protocol;
    FString Host;
    INT Port;
    FString Map;
    FString Op;                    // an array of strings; only the constructor looks inside
    FString Portal;
    INT Valid;
};

extern UObject *GObjTransientPkg;

// The class record's constructor function lies past the members the shared header has.
struct FClassConstructorView {
    BYTE unk_0[0x104];
    void (__cdecl *ClassConstructor)(void *);
};

template<class T> inline T *ConstructObject(UClass *Class, UObject *Outer, FName Name = NAME_None,
                                            DWORD Flags = 0)
{
    T *Result = (T *)UObject::StaticAllocateObject(Class, Outer, Name, Flags, 0, GError, 0, 0);
    if (Result)
        ((FClassConstructorView *)Class)->ClassConstructor(Result);
    return Result;
}

class UNetDriver : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual UBOOL InitListen(void *Notify, FURL &LocalURL, FString &Error);

    static UClass PrivateStaticClass;
};

class FUbiClient {
public:
    BYTE OpenConnection(const TCHAR *Address, _WORD Port);

    BYTE unk_0[0x730];
    UNetDriver *AddressDriver;
};

// FUbiClient::OpenConnection: replaces the driver by one for this address.
BYTE FUbiClient::OpenConnection(const TCHAR *Address, _WORD Port)
{
    TCHAR Text[256];
    appSprintf(Text, L"unreal://%s:%d/Empty.unr", Address, Port);
    FURL URL(0, Text, TRAVEL_Absolute);
    FString Error;
    UClass *Class = UObject::StaticLoadClass(&UNetDriver::PrivateStaticClass, 0, NAME_NetDriverPackage,
        NAME_None, NAME_NetDriverClass, 0, 1, 0);
    if (AddressDriver)
        delete AddressDriver;
    AddressDriver = ConstructObject<UNetDriver>(Class, GObjTransientPkg);
    if (!AddressDriver->InitListen(0, URL, Error))
        AddressDriver = 0;
    return AddressDriver != 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_OpenConnection(FUbiClient *Client, const TCHAR *Address, INT *Values)
{
    Values[0] = Client[0].OpenConnection(Address, Values[1]);
    Values[0] = Client[1].OpenConnection(Address + 1, Values[2]);
}
