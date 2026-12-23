// text_buffer_static_constructor.cpp -- the text buffer takes a line, and its factory describes
// itself

#include "text_buffer.h"

// Room for one more element.
inline void *operator new(unsigned int, TArray<FString> &Array)
{
    INT Index = Array.Add();
    return &Array(Index);
}

// UTextBuffer::Serialize
void UTextBuffer::Serialize(const TCHAR *Data, EName Event)
{
    Text += Data;
}

// UTextBufferFactory::StaticConstructor
void UTextBufferFactory::StaticConstructor()
{
    SupportedClass = UTextBuffer::StaticClass();
    bCreateNew = 0;
    bText = 1;
    new(Formats) FString(L"txt;Text files");
}
