// log_and_list_owners.h -- engine and menu script classes with the arrays and strings they own
//
// Member names, element types and offsets are those of the script packages Engine and GUI. Parent
// classes list the size the executable gives them, not their members. TArrayNoInit and
// FStringNoInit are the names classes/sbase_array_owners.h gives the same member types.
#ifndef VERSUS_CLASSES_LOG_AND_LIST_OWNERS_H
#define VERSUS_CLASSES_LOG_AND_LIST_OWNERS_H

#include "../core/member_array_types.h"

// The array and string members of a script class. The class object gives them their values. The
// compiler writes the destructor.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit();
};

class FStringNoInit : public FString {
public:
    FStringNoInit();
};

class AActor : public UObject {
public:
    virtual ~AActor();
    BYTE unk_28[0x2f8 - 0x28];
};

class AInfo : public AActor {
public:
    virtual ~AInfo();
};

class AKeypoint : public AActor {
public:
    virtual ~AKeypoint();
};

class AZoneInfo : public AInfo {
public:
    virtual ~AZoneInfo();

    BYTE                      unk_2f8[0x304 - 0x2f8];
    FStringNoInit             LocationName;
    BYTE                      unk_310[0x334 - 0x310];
    TArrayNoInit<AZoneInfo *> ManualExcludes;
};

// Engine.DecorationList.DecorationType
struct FDecorationType { BYTE unk_0[0x24]; };

class ADecorationList : public AKeypoint {
public:
    virtual ~ADecorationList();

    TArrayNoInit<FDecorationType> Decorations;
};

// Engine.SLogManager.LogVar
struct FLogVar {
    BYTE    Type;
    FString sTag;
    BYTE    bIndex;
};

// Engine.SLogManager.LogTimer
struct FLogTimer {
    INT StartTime;
    INT TotalTime;
};

class ASLogManager : public AActor {
public:
    virtual ~ASLogManager();

    FStringNoInit           LogFileName;
    FStringNoInit           EventFileName;
    INT                     iEventPnt;
    DWORD                   bLogEnabled : 1;
    TArrayNoInit<FLogVar>   LogValues;
    TArrayNoInit<INT>       intValues;
    TArrayNoInit<FLOAT>     floatValues;
    TArrayNoInit<FString>   StringValues;
    TArrayNoInit<FLogTimer> TimerValues;
};

class UGUIVertList : public UObject {
public:
    virtual ~UGUIVertList();
    BYTE unk_28[0x1d0 - 0x28];
};

// GUI.GUI.GUIListElem
struct FGUIListElem {
    FString  Item;
    UObject *ExtraData;
    FString  ExtraStrData;
};

class UGUIList : public UGUIVertList {
public:
    virtual ~UGUIList();

    BYTE                       TextAlign;
    TArrayNoInit<FGUIListElem> Elements;
};

#endif
