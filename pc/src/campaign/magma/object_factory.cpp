// object_factory.cpp -- makes the objects of a package by their type
#include "factories.h"
#include "edit_box.h"
#include "handlers.h"
#include "instances.h"
#include "list_content.h"
#include "package.h"
#include "slider_content.h"

namespace magma {

// GetObjectFactory
ObjectFactory *GetObjectFactory()
{
    return objectFactory;
}

// DestroyObjectFactory
void DestroyObjectFactory()
{
    delete objectFactory;
    objectFactory = 0;
}

// ObjectFactory::ObjectFactory
ObjectFactory::ObjectFactory(ContentFactory *inContents, ReaderFactory *inReaders,
                             ActionFactory *inActions,
    StreamFactory *inStreams)
    : contents(inContents), readers(inReaders), actions(inActions), streams(inStreams)
{
}

// ObjectFactory::~ObjectFactory
ObjectFactory::~ObjectFactory()
{
    delete contents;
    delete readers;
    delete actions;
    delete streams;
}

// ObjectFactory::CreateMaterial
Material *ObjectFactory::CreateMaterial()
{
    return contents->CreateMaterial();
}

// ObjectFactory::CreateMarkupReader
MarkupReader *ObjectFactory::CreateMarkupReader(Package *package, const char *directory,
                                                const PackageList &packages)
{
    return readers->CreateMarkupReader(package, directory, packages);
}

// ObjectFactory::CreateBinaryReader
BinaryReader *ObjectFactory::CreateBinaryReader(Package *package, const char *directory,
                                                const PackageList &packages)
{
    return readers->CreateBinaryReader(package, directory, packages);
}

// ObjectFactory::CreateMarkupWriter
Visitor *ObjectFactory::CreateMarkupWriter(Package *package, const char *directory)
{
    return readers->CreateMarkupWriter(package, directory);
}

// ObjectFactory::CreateBinaryWriter
Visitor *ObjectFactory::CreateBinaryWriter(Package *package, const char *directory)
{
    return readers->CreateBinaryWriter(package, directory);
}

// ObjectFactory::CreateAction
Action *ObjectFactory::CreateAction(int type)
{
    return actions->CreateAction(type);
}

// ObjectFactory::CreateInputStream
InputStream *ObjectFactory::CreateInputStream()
{
    return streams->CreateInputStream();
}

// CreateObjectFactory
void CreateObjectFactory(ContentFactory *contents, ReaderFactory *readers, ActionFactory *actions,
    StreamFactory *streams)
{
    objectFactory = new ObjectFactory(contents, readers, actions, streams);
}

// ObjectFactory::CreateKeyframe
Keyframe *ObjectFactory::CreateKeyframe(int type)
{
    switch (type) {
    case CONTENT_Image:
        return new ImageKeyframe;
    case CONTENT_Text:
        return new TextKeyframe;
    case CONTENT_RectShape:
        return new RectShapeKeyframe;
    case CONTENT_AreaInst:
    case CONTENT_AutonomousAreaInst:
    case CONTENT_ButtonInst:
    case CONTENT_CheckBoxInst:
    case CONTENT_RadioButtonInst:
    case CONTENT_EditBox:
    case CONTENT_List:
    case CONTENT_Slider:
        return new PositionKeyframe;
    case CONTENT_Placeholder:
        return new RectKeyframe;
    }
    return 0;
}

// ObjectFactory::CreateContent
Content *ObjectFactory::CreateContent(int type)
{
    switch (type) {
    case CONTENT_Image:
        return contents->CreateImage();
    case CONTENT_Text:
        return contents->CreateText();
    case CONTENT_RectShape:
        return contents->CreateRectShape();
    case CONTENT_ButtonInst:
        return new ButtonInst;
    case CONTENT_CheckBoxInst:
        return new CheckBoxInst;
    case CONTENT_RadioButtonInst:
        return new RadioButtonInst;
    case CONTENT_AreaInst:
        return new AreaInst;
    case CONTENT_AutonomousAreaInst:
        return new AutonomousAreaInst;
    case CONTENT_List:
        return new List(false, true, false);
    case CONTENT_EditBox:
        return new EditBox;
    case CONTENT_Slider:
        return new Slider;
    case CONTENT_Placeholder:
        return contents->CreatePlaceholder();
    }
    return 0;
}

// ObjectFactory::CreateArea
Area *ObjectFactory::CreateArea(int type)
{
    switch (type) {
    case AREA_Area:
        return new Area;
    case AREA_Button:
        return new ButtonArea;
    case AREA_Page:
        return new Page;
    case AREA_CheckBox:
        return new CheckBoxArea;
    case AREA_Cursor:
        return new Cursor;
    }
    return 0;
}

// ObjectFactory::CreateHandler
WidgetHandler *ObjectFactory::CreateHandler(int type)
{
    switch (type) {
    case 1:
        return new ActionEventHandler(true);
    }
    return 0;
}

// ObjectFactory::CreateChild
Child *ObjectFactory::CreateChild(int type)
{
    switch (type) {
    case CONTENT_AreaInst:
    case CONTENT_AutonomousAreaInst:
    case CONTENT_Image:
    case CONTENT_RectShape:
    case CONTENT_Text:
    case CONTENT_Placeholder:
        return new Child(CreateContent(type));
    case CONTENT_ButtonInst:
    case CONTENT_EditBox:
    case CONTENT_List:
    case CONTENT_Slider:
        return new Widget(CreateContent(type));
    case CONTENT_CheckBoxInst:
        return new CheckButton(CreateContent(CONTENT_CheckBoxInst));
    case CONTENT_RadioButtonInst:
        return new RadioButton(CreateContent(CONTENT_RadioButtonInst));
    }
    return 0;
}

// ObjectFactory::CreatePackage
Package *ObjectFactory::CreatePackage(const char *name)
{
    return new Package(name);
}

} // namespace magma
