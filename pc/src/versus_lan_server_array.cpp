// versus_lan_server_array.cpp -- the destructor of the array that lists the servers a LAN client
// has found
#include "versus_build.h"
#include "unreal_types.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum, sizeof(T)); }
};

// One server a client link has heard of; versus_lan_links.h names its members.
struct FLanServer {
    BYTE unk_0[0xa8];
};

// The servers the client links of this process have found.
TArray<FLanServer> GLanServers;

// Scaffolding for the link, not part of the unit.
void Driver_LanServerArray(TArray<FLanServer> *Arrays)
{
    Arrays[0].~TArray<FLanServer>();
    Arrays[1].~TArray<FLanServer>();
}
