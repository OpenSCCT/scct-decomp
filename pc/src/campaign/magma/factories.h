// factories.h -- what makes the objects of a package
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_FACTORIES_H
#define CAMPAIGN_MAGMA_FACTORIES_H

#include "actions.h"
#include "children.h"
#include "fonts.h"
#include "materials.h"
#include "streams.h"

namespace magma {

class BinaryReader;
class MarkupReader;

// Makes the contents that need the engine. The program supplies it.
class ContentFactory {
public:
    DECLARE_MAGMA_ALLOCATION

    virtual Content *CreateImage() = 0;
    virtual Content *CreateText() = 0;
    virtual Content *CreateRectShape() = 0;
    virtual Content *CreatePlaceholder() = 0;
    virtual Material *CreateMaterial() = 0;
};

// Makes what reads and writes the files of a package. Vtable at VA 0x1113a988.
class ReaderFactory {
public:
    DECLARE_MAGMA_ALLOCATION

    ReaderFactory();
    virtual ~ReaderFactory();
    virtual MarkupReader *CreateMarkupReader(Package *package, const char *directory,
                                             const PackageList &packages);
    virtual BinaryReader *CreateBinaryReader(Package *package, const char *directory,
                                             const PackageList &packages);
    // The game has no writers.
    virtual Visitor *CreateMarkupWriter(Package *package, const char *directory);
    virtual Visitor *CreateBinaryWriter(Package *package, const char *directory);
};

// Makes actions by their type. Vtable at VA 0x110db398.
class ActionFactory {
public:
    DECLARE_MAGMA_ALLOCATION

    virtual Action *CreateAction(int type);
    virtual Action *CreateGotoFrameAction();
    virtual Action *CreateContinueAction();
    virtual Action *CreateStopAction();
    virtual Action *CreatePushPageAction();
    virtual Action *CreatePopPageAction();
};

// Vtable at VA 0x1113a99c.
class StreamFactory {
public:
    DECLARE_MAGMA_ALLOCATION

    StreamFactory();
    virtual ~StreamFactory();
    virtual InputStream *CreateInputStream();
};

// Makes the objects of a package by their type. Vtable at VA 0x1113a6e8.
class ObjectFactory {
public:
    DECLARE_MAGMA_ALLOCATION

    ObjectFactory(ContentFactory *inContents, ReaderFactory *inReaders, ActionFactory *inActions,
        StreamFactory *inStreams);
    virtual ~ObjectFactory();

    Material *CreateMaterial();
    MarkupReader *CreateMarkupReader(Package *package, const char *directory,
                                     const PackageList &packages);
    BinaryReader *CreateBinaryReader(Package *package, const char *directory,
                                     const PackageList &packages);
    Visitor *CreateMarkupWriter(Package *package, const char *directory);
    Visitor *CreateBinaryWriter(Package *package, const char *directory);
    Action *CreateAction(int type);
    InputStream *CreateInputStream();
    Keyframe *CreateKeyframe(int type);
    Content *CreateContent(int type);
    Area *CreateArea(int type);
    WidgetHandler *CreateHandler(int type);
    Child *CreateChild(int type);
    Package *CreatePackage(const char *name);

private:
    ContentFactory *contents;
    ReaderFactory *readers;
    ActionFactory *actions;
    StreamFactory *streams;
};

extern ObjectFactory *objectFactory;

ObjectFactory *GetObjectFactory();
void CreateObjectFactory(ContentFactory *contents, ReaderFactory *readers, ActionFactory *actions,
    StreamFactory *streams);
void DestroyObjectFactory();

// Makes an empty font by its type. The program supplies it.
class FontFactory {
public:
    DECLARE_MAGMA_ALLOCATION

    virtual Font *CreateFont(int type) = 0;
};

// Keeps the fonts that packages share.
class FontManager {
public:
    DECLARE_MAGMA_ALLOCATION

    FontManager(FontFactory *inFactory);
    ~FontManager();

    Font *CreateFont(int type);
    // None gives 0.
    FontReference FindFont(const char *name) const;
    void SetDirectory(const String &value);
    // Drops the fonts that nobody else holds.
    void RemoveUnused();
    FontReference LoadFont(const char *name, int type, Package *package);
    // The font with this name, loaded on first use.
    FontReference GetFont(const char *name, int type, Package *package);

private:
    std::vector<FontReference, Allocator<FontReference> > fonts;
    FontFactory *factory;
    String directory;
};

extern FontManager *fontManager;

FontManager *GetFontManager();
void CreateFontManager(FontFactory *factory);
void DestroyFontManager();

} // namespace magma

#endif // CAMPAIGN_MAGMA_FACTORIES_H
