// text_buffer_factory.cpp -- the class that makes text buffers from files
#include "factory.h"
#include "text_buffer.h"

// Core.TextBufferFactory: 0x68 bytes, UFactory with nothing added
class UTextBufferFactory : public UFactory {
public:
    void StaticConstructor();
};

// UTextBufferFactory::StaticConstructor (0x3deb40): text files become text buffers
void UTextBufferFactory::StaticConstructor()
{
    SupportedClass = UTextBuffer::StaticClass();
    bCreateNew = 0;
    bText = 1;
    new(Formats) FString(L"txt;Text files");
}
