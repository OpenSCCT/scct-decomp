// versus_mgm_file_reader.h -- the reader of .mgm menu files and the objects it fills
#ifndef VERSUS_MGM_FILE_READER_H
#define VERSUS_MGM_FILE_READER_H

#include "versus_mgm_heap.h"
#include "versus_markup.h"
#include "versus_mgm_reference.h"
#include "unreal_types.h"
#include <string.h>

// The attribute names are the ones the reader looks for. Class and member names are invented
// from them; each class declares what the reader uses of it.

// The checksum of a name, or the number a file gives.
class MgmId {
public:
    MgmId() : Value(0) {}
    MgmId(DWORD InValue) : Value(InValue) {}

    DWORD Value;
};

MgmId MgmNameId(const char *Name);

// The library's name tables, one for each kind of enumerated attribute.
enum EMgmNameTable {
    MGMNAMES_Interpolation = 1,
    MGMNAMES_Element = 2,
    MGMNAMES_Alignment = 3,
    MGMNAMES_Direction = 4,
    MGMNAMES_Action = 7,
    MGMNAMES_Orientation = 10,
    MGMNAMES_Order = 11,
    MGMNAMES_Timing = 12,
    MGMNAMES_Blending = 13,
    MGMNAMES_Mask = 14,
    MGMNAMES_Handler = 16,
    MGMNAMES_Event = 17
};

const char *GetMgmName(INT Table, INT Index);
INT FindMgmNameIndex(INT Table, const char *Name);

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, MagmaAllocator<wchar_t> >
    MagmaWideString;

MagmaWideString MgmWiden(const char *Text);

class MgmFileReader;
class MgmFont;
class MgmMaterial;

// An object that takes the reader to the method for its class.
class MgmReadable {
public:
    virtual ~MgmReadable();
    virtual void Accept(MgmFileReader &Reader);
};

class MgmFile {
public:
    MgmFont *FindFont(const char *Name);
    MgmMaterial *FindMaterial(MgmId Id);
    MgmMaterial *FindNamedMaterial(const char *Name) { return FindMaterial(MgmNameId(Name)); }

    BYTE unk_00[0x40];
    MagmaString Name;
};

class MgmFileList;

MgmFile *FindMgmFile(MgmFileList *Files, const char *Name);

class MgmKeyInterpolation;
class MgmPositionKeyframe;
struct MgmPoint;

class MgmKeyframe : public MgmReadable {
public:
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);
    virtual void Translate(const MgmPositionKeyframe &Offset);
    virtual void GetPosition(MgmPoint &Position) const;
    virtual void SetPosition(const MgmPoint &Position);
    virtual void SetRotation(FLOAT Value);

    FLOAT Rotation;
    DWORD StateColor;
};

class MgmContent : public MgmReadable {
public:
    virtual void Draw();
    virtual INT GetType() const;

    MgmKeyframe *Keyframe;
};

class MgmAction : public MgmReadable {
};

struct MgmLinkNames {
    void SetFileName(const char *InName) { FileName = InName; }

    MgmId AreaId;
    MagmaString FileName;
};

class MgmAreaLink : public MgmReadable {
public:
    void SetTiming(INT Index);

    void *Timing;
    void *Area;
    MgmFile *File;
    MgmLinkNames *Names;
};

class MgmLinkAction : public MgmReadable {
public:
    MgmAreaLink Link;
};

class MgmTextContent : public MgmContent {
public:
    void SetText(const wchar_t *InText)
    {
        Text = InText;
        bNamedText = false;
    }

    void SetBold(bool Value) { bBold = Value; }
    void SetItalics(bool Value) { bItalics = Value; }
    void SetUnderlined(bool Value) { bUnderlined = Value; }
    void SetWrapping(bool Value) { bWrapping = Value; }
    void SetClipping(bool Value) { bClipping = Value; }
    void SetEllipsis(bool Value) { bEllipsis = Value; }
    void SetAutoSized(bool Value) { bAutoSized = Value; }

    MgmFont *Font;
    const wchar_t *Text;
    INT Alignment : 3;
    BYTE bBold : 1;
    BYTE bUnderlined : 1;
    BYTE bItalics : 1;
    BYTE bWrapping : 1;
    BYTE bClipping : 1;
    BYTE bEllipsis : 1;
    BYTE bAutoSized : 1;
    BYTE bUnk_80 : 1;
    BYTE bUnk_100 : 1;
    BYTE bNamedText : 1;
};

class MgmImageContent : public MgmContent {
public:
    MgmMaterial *Material;
    INT Blending;
};

class MgmAreaContent : public MgmContent {
public:
    void SetDefaultText(const wchar_t *InText)
    {
        DefaultText = InText;
        bNamedText = false;
    }

    MgmAreaLink Link;
    BYTE Texts[0xc];
    BYTE Images[0xc];
    MgmMaterial *DefaultMaterial;
    const wchar_t *DefaultText;
    bool bNamedText;
};

class MgmSlider : public MgmContent {
public:
    void SetRange(INT InMin, INT InMax);
    void SetSnapping(bool Value) { bSnapping = Value; }

    FLOAT Times[4];
    MgmAreaLink Header;
    MgmAreaLink Footer;
    MgmAreaLink Knob;
    MgmAreaLink Handle;
    INT RangeMin;
    INT RangeMax;
    FLOAT Value;
    INT Margin;
    INT PressedPart;
    INT HoverPart;
    INT Orientation;
    INT Order;
    short Bounds[4][4];
    bool Playing[4];
    BYTE bLoops : 1;
    BYTE bEnabled : 1;
    BYTE bDragging : 1;
    BYTE bSnapping : 1;
};

class MgmTimedKey : public MgmReadable {
public:
    std::vector<MgmAction *, MagmaAllocator<MgmAction *> > Actions;
    INT Frame;
    MgmKeyframe *Value;
    INT Interpolation;
};

// The actions an event starts.
class MgmActionTable : public MgmReadable {
public:
    void AddAction(MgmAction *Action, INT Event);
};

struct MgmHandler : SharedObject {
};

struct MgmActionHandler : MgmHandler {
    BYTE bActive;
    MgmActionTable Actions;
};

typedef MgmReference<MgmHandler> MgmHandlerReference;

class MgmElement : public MgmReadable {
public:
    void AddKey(MgmTimedKey *Key);
    void ReduceKeys();
    void SetHidden(bool Value) { bHidden = Value; }

    bool bVisible;
    bool bHidden;
    MagmaString Name;
    MgmId Id;
    INT CurrentKey;
    MgmContent *Content;
    std::vector<MgmTimedKey *, MagmaAllocator<MgmTimedKey *> > Keys;
    std::vector<MgmHandlerReference, MagmaAllocator<MgmHandlerReference> > DrawHandlers;
    INT MaskMode;
};

class MgmWidget : public MgmElement {
public:
    void PushHandler(MgmHandlerReference Handler);
    void SetDefault(bool Value) { bDefault = Value; }

    MagmaString NeighborNames[4];
    MgmWidget *Neighbors[4];
    BYTE bDefault : 1;
};

class MgmArea : public MgmReadable {
public:
    void SetTime(FLOAT Seconds, BYTE Update);
    void SetFrameRate(INT Rate) { MillisecondsPerFrame = 1000 / Rate; }
    void SetFrame(INT Frame) { SetTime(MillisecondsPerFrame * Frame * 0.001f, 0); }
    void AddElement(MgmElement *Element);

    MagmaString Name;
    MgmId Id;
    std::vector<MgmElement *, MagmaAllocator<MgmElement *> > Elements;
    FLOAT Time;
    INT MillisecondsPerFrame;
    BYTE Playing, Visible;
};

// Makes the objects a file names by kind.
class MgmObjectFactory {
public:
    MgmAction *CreateAction(INT Kind);
    MgmTimedKey *CreateTimedKey(INT ContentType);
    MgmActionHandler *CreateHandler(INT Kind);
    MgmElement *CreateElement(INT Kind);
    const wchar_t *CreateText(const wchar_t *Section, const wchar_t *Key);
};

MgmObjectFactory *GetMgmObjectFactory();

// A file the host of the library opens.
class MgmStream {
public:
    virtual ~MgmStream();
    virtual bool Open(const char *Name);
    virtual void Close();
    virtual void Read(void *Buffer, INT Bytes);
    virtual INT GetSize();
};

class MgmHost {
public:
    virtual void HostSlot0();
    virtual MgmStream *CreateStream();
};

MgmHost *GetMgmHost();

// The base of the visitors of a menu file's objects.
class MgmReader {
public:
    virtual ~MgmReader() {}
};

// The objects versus_mgm_reader_objects.h lays out.
class MgmListContent;
class MgmTextEntry;
class MgmPage;
class MgmStateArea;
class MgmToggleArea;
class MgmCursor;
class MgmRectKeyframe;
class MgmTextKeyframe;
class MgmImageKeyframe;
class MgmNamedMaterial;
class MgmFrameAction;
class MgmPageAction;
class MgmClosePagesAction;
class MgmSoundAction;
class MgmFontBase;

// Fills a menu file's objects from its document. Vtable at VA 0x10bf1730; the methods are named
// for the class each one fills.
class MgmFileReader : public MgmReader {
public:
    virtual ~MgmFileReader();
    virtual void ReadFile(MgmFile &InFile);
    virtual void ReadTextContent(MgmTextContent &Content);
    virtual void ReadImageContent(MgmImageContent &Content);
    virtual void ReadListContent(MgmListContent &Content);
    virtual void ReadTextEntry(MgmTextEntry &Entry);
    virtual void ReaderSlot6();
    virtual void ReadSlider(MgmSlider &Slider);
    virtual void ReadAreaContent(MgmAreaContent &Content);
    virtual void ReaderSlot9();
    virtual void ReaderSlot10();
    virtual void ReaderSlot11();
    virtual void ReadArea(MgmArea &InArea);
    virtual void ReadPage(MgmPage &Page);
    virtual void ReadStateArea(MgmStateArea &InArea);
    virtual void ReadToggleArea(MgmToggleArea &InArea);
    virtual void ReadCursor(MgmCursor &Cursor);
    virtual void ReadElement(MgmElement &InElement);
    virtual void ReadTimedKey(MgmTimedKey &Key);
    virtual void ReadKeyframe(MgmKeyframe &Keyframe);
    virtual void ReadRectKeyframe(MgmRectKeyframe &Keyframe);
    virtual void ReadPositionKeyframe(MgmPositionKeyframe &Keyframe);
    virtual void ReadTextKeyframe(MgmTextKeyframe &Keyframe);
    virtual void ReadImageKeyframe(MgmImageKeyframe &Keyframe);
    virtual void ReadWidget(MgmWidget &Widget);
    virtual void ReadCheckButton(MgmWidget &Button);
    virtual void ReaderSlot26();
    virtual void ReadAreaLink(MgmAreaLink &Link);
    virtual void ReadMaterial(MgmNamedMaterial &Material);
    virtual void ReadFrameAction(MgmFrameAction &Action);
    virtual void ReadLinkAction(MgmLinkAction &Action);
    virtual void ReaderSlot31();
    virtual void ReadPageAction(MgmPageAction &Action);
    virtual void ReadClosePagesAction(MgmClosePagesAction &Action);
    virtual void ReadSoundAction(MgmSoundAction &Action);
    virtual void ReadActionTable(MgmActionTable &Table);
    virtual void ReaderSlot36();
    virtual void ReaderSlot37();
    virtual void ReadFont(MgmFontBase &Font);
    virtual bool Load(const char *Name);

    CMarkup Document;
    MgmArea *LastActiveArea;
    MgmFile *File;
    FLOAT Version;
    MagmaString Directory;
    MgmFileList *Files;
    INT NumErrors;
    MgmArea *Area;
    MgmElement *Element;
};

#endif
