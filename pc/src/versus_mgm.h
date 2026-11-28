#ifndef VERSUS_MGM_H
#define VERSUS_MGM_H

#include "versus_build.h"
#include "unreal_types.h"
#include <vector>

// Hud.mgm uses the CRC32 of a lowercase name as each serialized resource ID.
class MgmId {
    DWORD Value;
public:
    bool operator==(const MgmId &Other) const { return Value == Other.Value; }
};

MgmId MgmNameId(const ANSICHAR *Name);

struct MgmImageRegion;
struct MgmImage;

struct MgmContent;
struct MgmTimedKey;

class MgmChild {
public:
    BYTE UnknownBeforeVisible[4];
    BYTE Visible;
    BYTE UnknownBeforeId[0x24 - 5];
    MgmId Id;
    INT CurrentKey;
    MgmContent *Content;
    std::vector<MgmTimedKey *> Keys;
    INT FindKey(FLOAT Seconds, INT MillisecondsPerFrame) const;
    MgmId GetId() const;
    void EvaluateTime(FLOAT Seconds, INT MillisecondsPerFrame, BYTE Update);
    void SetTime(FLOAT Seconds, INT MillisecondsPerFrame, BYTE Update);
    void Tick(FLOAT Seconds, FLOAT DeltaSeconds, INT MillisecondsPerFrame, BYTE Update);
};

struct MgmMouseEvent;

class MgmArea {
public:
    BYTE UnknownBeforeId[0x20];
    MgmId Id;
    BYTE UnknownBeforeChildren[4];
    MgmChild **Children;
    MgmChild **ChildrenEnd;
    MgmChild **ChildrenCapacity;
    FLOAT Time;
    INT MillisecondsPerFrame;
    BYTE Playing, Visible;

    void Activate();
    void Deactivate();
    void PagePushed(MgmArea *Page);
    void PagePopped(MgmArea *Page);
    bool UpdateMouse(const MgmMouseEvent &Mouse);

    INT NumChildren() const { return Children == 0 ? 0 : ChildrenEnd - Children; }
    void SetTime(FLOAT Seconds, BYTE Update);
    void SetFrame(INT Frame, BYTE Update);
    void SetPlaying(BYTE Value);
    INT GetFrame() const;
    void Tick(FLOAT DeltaSeconds);
    MgmImageRegion &GetBounds(MgmImageRegion &Bounds) const;
    MgmId GetId() const;
    MgmChild *FindChild(MgmId Id);
    MgmChild *GetChild(MgmId Id);
    MgmChild *GetChild(const ANSICHAR *Name);
    void SetVisible(BYTE Value, BYTE IncludeChildren);
};

class MgmMaterial {
public:
    BYTE UnknownBeforeId[0x20];
    MgmId Id;
    MgmId GetId() const;
};

class MgmPackage {
public:
    BYTE UnknownBeforeAreas[8];
    MgmArea **Areas;
    MgmArea **AreasEnd;
    MgmArea **AreasCapacity;
    BYTE Unknown14[4];
    MgmMaterial **Materials, **MaterialsEnd, **MaterialsCapacity;
    MgmMaterial *FindMaterial(MgmId Id);
    MgmMaterial *GetMaterial(const ANSICHAR *Name);
    MgmArea *FindArea(MgmId Id);
};

MgmMaterial *FindMgmMaterial(MgmPackage *Package, const ANSICHAR *Name);
MgmArea *FindMgmArea(MgmPackage *Package, const ANSICHAR *Name);
MgmArea *FindMgmArea(MgmPackage *Package, MgmId Id);
MgmChild *FindMgmChild(MgmArea *Area, const ANSICHAR *Name);
MgmChild *FindMgmChild(MgmArea *Area, MgmId Id);

#endif
