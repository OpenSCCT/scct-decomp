// factories.cpp -- makes the readers, streams and contents of a package
#include "factories.h"
#include "binary_reader.h"
#include "instances.h"
#include "manager.h"
#include "markup_reader.h"
#include "text.h"

namespace magma {

// ReaderFactory::ReaderFactory
ReaderFactory::ReaderFactory()
{
}

// ReaderFactory::~ReaderFactory
ReaderFactory::~ReaderFactory()
{
}

// ReaderFactory::CreateMarkupReader
MarkupReader *ReaderFactory::CreateMarkupReader(Package *package, const char *directory,
                                                const PackageList &packages)
{
    return new MarkupReader(package, directory, packages);
}

// ReaderFactory::CreateBinaryReader
BinaryReader *ReaderFactory::CreateBinaryReader(Package *package, const char *directory,
                                                const PackageList &packages)
{
    return new BinaryReader(package, directory, packages);
}

// ReaderFactory::CreateMarkupWriter
Visitor *ReaderFactory::CreateMarkupWriter(Package *, const char *)
{
    return 0;
}

// ReaderFactory::CreateBinaryWriter
Visitor *ReaderFactory::CreateBinaryWriter(Package *, const char *)
{
    return 0;
}

// StreamFactory::StreamFactory
StreamFactory::StreamFactory()
{
}

// StreamFactory::~StreamFactory
StreamFactory::~StreamFactory()
{
}

// StreamFactory::CreateInputStream
InputStream *StreamFactory::CreateInputStream()
{
    return new BinaryInputStream;
}

// ContentFactory::CreateText
Content *ContentFactory::CreateText()
{
    return new Text;
}

// ContentFactory::CreateImage
Content *ContentFactory::CreateImage()
{
    return new Image;
}

// ContentFactory::CreateRectShape
Content *ContentFactory::CreateRectShape()
{
    return new RectShape;
}

// ContentFactory::CreatePlaceholder
Content *ContentFactory::CreatePlaceholder()
{
    return new Placeholder;
}

// Host::~Host
Host::~Host()
{
}

} // namespace magma
