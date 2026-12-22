// versus_mgm_reader_objects.h -- objects of a menu file the reader fills besides areas and elements
#ifndef VERSUS_MGM_READER_OBJECTS_H
#define VERSUS_MGM_READER_OBJECTS_H

#include "versus_mgm_file_reader.h"

// Names are invented from the attributes the reader looks for; the offsets are the reader's.

// The name tables only these objects use.
enum EMgmObjectNameTable {
    MGMNAMES_State = 5,
    MGMNAMES_ToggleState = 6,
    MGMNAMES_HeaderFooter = 9
};

struct MgmPoint {
    MgmPoint() : X(0), Y(0) {}
    MgmPoint(short InX, short InY) : X(InX), Y(InY) {}

    short X, Y;
};

struct MgmImageRegion {
    MgmImageRegion() {}
    MgmImageRegion(short InLeft, short InRight, short InTop, short InBottom)
        : Left(InLeft), Right(InRight), Top(InTop), Bottom(InBottom) {}

    short Left, Right, Top, Bottom;
};

// Four byte-sized color parts in one word. A file gives the lowest one first.
inline DWORD MgmColor(INT Fourth, INT Third, INT Second, INT First)
{
    return ((Fourth << 8 | Third) << 8 | Second) << 8 | First;
}

// A list of buttons between a header and a footer.
class MgmListContent : public MgmContent {
public:
    BYTE unk_08[0xc];
    MgmAreaLink Item;
    MgmAreaLink Header;
    MgmAreaLink Footer;
    INT ButtonCount;
    BYTE unk_54[0xc];
    INT HeaderFooterPosition;
};

// A field text is typed into.
class MgmTextEntry : public MgmContent {
public:
    BYTE unk_08[8];
    MgmAreaLink Field;
    MgmAreaLink Cursor;
    BYTE unk_38[0x1c];
    short Limit;
};

class MgmPage : public MgmArea {
};

void LinkNeighbors(MgmPage *Page);

// An area whose states start at given frames.
class MgmStateArea : public MgmArea {
public:
    std::vector<INT, MagmaAllocator<INT> > StateFrames;
};

class MgmToggleArea : public MgmStateArea {
};

// An area drawn at the mouse, moved so that its hot spot is under the pointer.
class MgmCursor : public MgmArea {
public:
    void SetHotSpot(const MgmPoint &Point) { Origin = MgmPoint(-Point.X, -Point.Y); }

    MgmPoint Origin;
};

class MgmPositionKeyframe : public MgmKeyframe {
public:
    MgmPoint Position;
};

class MgmRectKeyframe : public MgmKeyframe {
public:
    MgmImageRegion Region;
};

class MgmTextKeyframe : public MgmRectKeyframe {
public:
    void SetHeight(FLOAT InHeight) { Height = InHeight; }

    DWORD TextColor;
    DWORD ShadowColor;
    FLOAT Height;
    char ShadowOffsetX;
    char ShadowOffsetY;
    INT Leading;
    INT Tracking;
    FLOAT OffsetY;
};

struct MgmAxisPair {
    FLOAT X, Y;
};

class MgmImageKeyframe : public MgmRectKeyframe {
public:
    void SetRotationCenter(short X, short Y)
    {
        RotationCenter.X = X;
        RotationCenter.Y = Y;
    }

    MgmPoint RotationCenter;
    MgmAxisPair Tiling;
    MgmAxisPair Offset;
    DWORD Color[4];
};

// An image of a file with the part of it to show.
class MgmNamedMaterial : public MgmReadable {
public:
    virtual bool Load(MgmFile *File, const char *Directory, const char *FileName);

    bool SetFile(MgmFile *File, const char *Directory, const char *FileName)
    {
        return Load(File, Directory, FileName);
    }
    void SetName(const char *InName);
    void SetRegion(const MgmImageRegion &InRegion) { Region = InRegion; }

    MagmaString Name;
    MgmId Id;
    MgmImageRegion Region;
};

// Takes the linked area to a frame.
class MgmFrameAction : public MgmLinkAction {
public:
    INT Frame;
};

// Opens the linked page.
class MgmPageAction : public MgmLinkAction {
public:
    void SetTopLevel(bool Value) { bTopLevel = Value; }

    bool bTopLevel;
    BYTE Priority;
};

class MgmClosePagesAction : public MgmAction {
public:
    BYTE MaxPriority;
};

class MgmSoundAction : public MgmAction {
public:
    INT Sound;
};

// The four margins a font adds to a glyph.
struct MgmGlyphMargins {
    MgmGlyphMargins() : Left(0), Right(0), Top(0), Bottom(0) {}

    BYTE Left, Right, Top, Bottom;
};

class MgmFontBase : public MgmReadable {
public:
    void SetSize(BYTE Size, const MgmGlyphMargins &InMargins);

    BYTE unk_04[0x45];
    BYTE LineHeight;
    MgmGlyphMargins Margins;
    INT OffsetY;
};

#endif
