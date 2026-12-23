// info_class_destructors.cpp -- destructors of the info actors that own strings and arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Member names and element types come from the script packages; a range named
// unk_<offset> holds members the destructors do not touch.
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// The array and string members of a script class. The class object constructs them, so the C++
// types have no constructor work of their own; the destructor is the parent's.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() {}
};

class FStringNoInit : public FString {
public:
    FStringNoInit() {}
};

class AReplicationInfo : public UObject {
public:
    virtual ~AReplicationInfo();                    // RVA 0xac4b0
    BYTE unk_28[0x2f8 - 0x28];
};

class ATeamInfo : public AReplicationInfo {
public:
    virtual ~ATeamInfo();                           // RVA 0xac550
    BYTE unk_2f8[0x324 - 0x2f8];
};

class AZoneInfo : public UObject {
public:
    virtual ~AZoneInfo();                           // RVA 0xadad0
    BYTE unk_28[0x340 - 0x28];
};

struct FSnapCameraFloorStruct {
    FLOAT FloorZ;
    class UTexture *FloorMapTexture;
};

class ALevelInfo : public AZoneInfo {
public:
    virtual ~ALevelInfo();

    BYTE                                 unk_340[0x394 - 0x340];
    TArrayNoInit<FSnapCameraFloorStruct> MapFloors;
    BYTE                                 unk_3a0[0x3e0 - 0x3a0];
    FStringNoInit                        Title;
    FStringNoInit                        Author;
    FStringNoInit                        LevelEnterText;
    FStringNoInit                        LocalizedPkg;
    BYTE                                 unk_410[0x41c - 0x410];
    FStringNoInit                        VisibleGroups;
    FStringNoInit                        SelectedGroups;
    BYTE                                 unk_434[0x4ac - 0x434];
    FStringNoInit                        ComputerName;
    FStringNoInit                        EngineVersion;
    FStringNoInit                        MinNetVersion;
    FStringNoInit                        PreCacheGame;
    BYTE                                 unk_4dc[0x4f8 - 0x4dc];
    TArrayNoInit<INT>                    ActionPoints;
    BYTE                                 unk_504[0x518 - 0x504];
    FStringNoInit                        NextURL;
    BYTE                                 unk_524[0x534 - 0x524];
    TArrayNoInit<class UMaterial *>      PrecacheMaterials;
    TArrayNoInit<class UStaticMesh *>    PrecacheStaticMeshes;
};

class AGameReplicationInfo : public AReplicationInfo {
public:
    virtual ~AGameReplicationInfo();

    FStringNoInit                                GameName;
    FStringNoInit                                m_ActualMapName;
    BYTE                                         unk_310[0x378 - 0x310];
    FStringNoInit                                ServerName;
    FStringNoInit                                ShortName;
    FStringNoInit                                AdminName;
    FStringNoInit                                AdminEmail;
    INT                                          ServerRegion;
    TArrayNoInit<class APlayerReplicationInfo *> PRIArray;
};

class ASTeamInfo : public ATeamInfo {
public:
    virtual ~ASTeamInfo();

    TArrayNoInit<FName>             PawnList;
    TArrayNoInit<FString>           NameOfMesh;
    TArrayNoInit<class UMaterial *> MaterialOfMesh;
    TArrayNoInit<FString>           aTipStrings;
    TArrayNoInit<class UClass *>    ClassInventory;
    BYTE                            bDisallowedInv;
    TArrayNoInit<class UClass *>    ClassWeapon;
};

// ASTeamInfo::~ASTeamInfo
ASTeamInfo::~ASTeamInfo()
{
    ConditionalDestroy();
}

// AGameReplicationInfo::~AGameReplicationInfo
AGameReplicationInfo::~AGameReplicationInfo()
{
    ConditionalDestroy();
}

// ALevelInfo::~ALevelInfo
ALevelInfo::~ALevelInfo()
{
    ConditionalDestroy();
}
