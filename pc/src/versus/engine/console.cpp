// UConsole::~UConsole (RVA 0xab640) from the Steam Versus payload.
// The deleting destructor at 0xab610 is @delete_UConsole@8, so this is the class
// destructor: ConditionalDestroy(), then the members in reverse order, then
// UInteraction::~UInteraction. Member names are neutral; the two 16-entry arrays
// of 12-byte elements are destroyed through one shared out-of-line destructor
// (0xa79000), likely the console's history/scrollback string rings.
#include "../build.h"
#include "../../unreal_containers.h"
#include "../core/memory_operators.h"
#include "../object/object.h"
#include "../object/object_destroy.h"
enum { INDEX_NONE = -1 };

// 12-byte element with its own out-of-line destructor (0xa79000).
struct FConsoleLine {
    ~FConsoleLine();
    void *Data;
    int ArrayNum;
    int ArrayMax;
};

class UInteraction : public UObject {
public:
    virtual ~UInteraction();
    BYTE unk_28[0x44 - 0x28];
};

class UConsole : public UInteraction {
public:
    virtual ~UConsole();
    FString Field44;
    FConsoleLine Lines50[16];
    unsigned char Data110[0xc];
    FConsoleLine Lines11C[16];
};

UConsole::~UConsole() { ConditionalDestroy(); }
