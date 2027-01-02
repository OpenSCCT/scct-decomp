// canvas_reset.cpp -- UCanvas: back to the whole view at the start of a picture
#include "../core/app_strings.h"


enum EFindName {
    FNAME_Find,
    FNAME_Add
};

// VIEW: part of FName, to be joined with object/name.h: here the class has a copy constructor, which lets the
// compiler build the name right in the place of the argument.
class FName {
public:
    FName(const TCHAR *Name, EFindName FindType = FNAME_Add);
    FName(const FName &Other) : Index(Other.Index) {}

private:
    INT Index;
};

class UFunction;

// VIEW: part of UObject, to be joined with object/object.h
class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    UFunction *FindFunctionChecked(FName Name, INT Global = 0);
};

// VIEW: part of UViewport, to be joined with engine/viewport.h
class UViewport {
public:
    BYTE unk_00[0x8c];
    INT  SizeX, SizeY;
};

// VIEW: part of UCanvas, to be joined with ucanvas.h
class UCanvas : public UObject {
public:
    void Update();
    void eventReset()
    {
        ProcessEvent(FindFunctionChecked(FName(L"Reset")), 0);
    }

    BYTE        unk_04[0x44];
    FLOAT       ClipX, ClipY;   // 0x48
    BYTE        unk_50[0x1c];
    INT         SizeX, SizeY;   // 0x6c
    BYTE        unk_74[8];
    UViewport  *Viewport;       // 0x7c
};

// UCanvas::Update
//
// Lets the script set its values back and takes the size of the viewport (slot 25 of UCanvas; the name is a guess from
// the order of the slots).
void UCanvas::Update()
{
    eventReset();
    SizeX = ClipX = Viewport->SizeX;
    SizeY = ClipY = Viewport->SizeY;
}
