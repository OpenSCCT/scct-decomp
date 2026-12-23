// object_factory.cpp -- makes the Magma library's objects from their stored kind
#include "interface/library.h"
#include "magma_globals.h"
#include "factory.h"

// MagmaShutdownC
void MagmaShutdownC()
{
    delete GMgmObjectFactory;
    GMgmObjectFactory = 0;
}

// MgmObjectFactory::MgmObjectFactory
MgmObjectFactory::MgmObjectFactory(MgmContentFactory *InContents, MgmReaderFactory *InReaders,
    MgmActionFactory *InActions)
    : Contents(InContents), Readers(InReaders), Actions(InActions)
{
}

// MgmObjectFactory::~MgmObjectFactory
MgmObjectFactory::~MgmObjectFactory()
{
    delete Contents;
    delete Readers;
    delete Actions;
}

// MgmObjectFactory::CreateKeyframe
MgmKeyframe *MgmObjectFactory::CreateKeyframe(INT Kind)
{
    switch (Kind) {
    case MGMCONTENT_Image:
        return new MgmImageKeyframe;
    case MGMCONTENT_Text:
        return new MgmTextKeyframe;
    case MGMCONTENT_Area:
    case MGMCONTENT_Button:
    case MGMCONTENT_CheckBox:
    case MGMCONTENT_RadioButton:
    case MGMCONTENT_EditBox:
    case MGMCONTENT_List:
    case MGMCONTENT_Slider:
        return new MgmPositionKeyframe;
    case MGMCONTENT_Placeholder:
        return new MgmRectKeyframe;
    }
    return 0;
}

// MgmCursor::MgmCursor
MgmCursor::MgmCursor()
{
}

// MgmObjectFactory::CreateTimedKey
MgmTimedKey *MgmObjectFactory::CreateTimedKey(INT Kind)
{
    return new MgmTimedKey(CreateKeyframe(Kind));
}

// MgmObjectFactory::CreateMaterial
MgmMaterial *MgmObjectFactory::CreateMaterial()
{
    return Contents->CreateMaterial();
}

// MgmObjectFactory::CreateReader
MgmPackageReader *MgmObjectFactory::CreateReader(MgmPackage *Package, const char *Directory,
    MgmPackageList &Packages)
{
    return Readers->CreateReader(Package, Directory, Packages);
}

// MgmObjectFactory::CreateAction
MgmAction *MgmObjectFactory::CreateAction(INT Kind)
{
    return Actions->CreateAction(Kind);
}

// MgmObjectFactory::CreateHandler
MgmActionHandler *MgmObjectFactory::CreateHandler(INT Kind)
{
    switch (Kind) {
    case 1:
        return new MgmActionHandler(true);
    }
    return 0;
}

// MgmObjectFactory::CreateText: the localized text of a key.
const TCHAR *MgmObjectFactory::CreateText(const TCHAR *Section, const TCHAR *Key)
{
    return Contents->LocalizeText(Section, Key);
}

// CreateMgmObjectFactory
void CreateMgmObjectFactory(MgmContentFactory *Contents, MgmReaderFactory *Readers,
    MgmActionFactory *Actions)
{
    GMgmObjectFactory = new MgmObjectFactory(Contents, Readers, Actions);
}

// MgmObjectFactory::CreateArea
MgmArea *MgmObjectFactory::CreateArea(INT Kind)
{
    switch (Kind) {
    case MGMAREA_Area:
        return new MgmArea;
    case MGMAREA_Button:
        return new MgmStateArea;
    case MGMAREA_Page:
        return new MgmPage;
    case MGMAREA_CheckBox:
        return new MgmToggleArea;
    case MGMAREA_Cursor:
        return new MgmCursor;
    }
    return 0;
}

// MgmObjectFactory::CreateContent
MgmContent *MgmObjectFactory::CreateContent(INT Kind)
{
    switch (Kind) {
    case MGMCONTENT_Image:
        return Contents->CreateImage();
    case MGMCONTENT_Text:
        return Contents->CreateText();
    case MGMCONTENT_Button:
        return new MgmButtonContent;
    case MGMCONTENT_CheckBox:
        return new MgmCheckBoxContent;
    case MGMCONTENT_RadioButton:
        return new MgmRadioButtonContent;
    case MGMCONTENT_Area:
        return new MgmAreaContent;
    case MGMCONTENT_List:
        return new MgmList(0, 1, 0);
    case MGMCONTENT_EditBox:
        return new MgmTextEntry;
    case MGMCONTENT_Slider:
        return new MgmSlider;
    case MGMCONTENT_Placeholder:
        return Contents->CreateRectContent();
    }
    return 0;
}

// MgmObjectFactory::CreateChild
MgmChild *MgmObjectFactory::CreateChild(INT Kind)
{
    switch (Kind) {
    case MGMCONTENT_Area:
    case MGMCONTENT_Image:
    case MGMCONTENT_Text:
    case MGMCONTENT_Placeholder:
        return new MgmChild(CreateContent(Kind));
    case MGMCONTENT_Button:
    case MGMCONTENT_EditBox:
    case MGMCONTENT_List:
    case MGMCONTENT_Slider:
        return new MgmWidget(CreateContent(Kind));
    case MGMCONTENT_CheckBox:
        return new MgmCheckButton(CreateContent(MGMCONTENT_CheckBox));
    case MGMCONTENT_RadioButton:
        return new MgmRadioButton(CreateContent(MGMCONTENT_RadioButton));
    }
    return 0;
}

// MgmSoundAction::MgmSoundAction: leaves the sound for the reader to set.
MgmSoundAction::MgmSoundAction()
{
}

// MgmReaderFactory::MgmReaderFactory
MgmReaderFactory::MgmReaderFactory()
{
}
