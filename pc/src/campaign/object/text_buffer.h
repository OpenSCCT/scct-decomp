// text_buffer.h -- UTextBuffer, a text that is an object
#ifndef CAMPAIGN_OBJECT_TEXT_BUFFER_H
#define CAMPAIGN_OBJECT_TEXT_BUFFER_H

#include "../core/containers.h"
#include "../core/output_device.h"
#include "object.h"

// Core.TextBuffer: 0x40 bytes (table at 0x11132a78)
class UTextBuffer : public UObject, public FOutputDevice {
public:
    UTextBuffer(const TCHAR *Str = L"");

    void Serialize(FArchive &Ar);                       // 0x3d9550
    void Serialize(const TCHAR *Data, EName Event);     // adds a line to the text

    INT     Pos;            // where the editor stands
    INT     Top;
    FString Text;

    DECLARE_LAZY_CLASS_IN(UTextBuffer, L"Core")
};

#endif // CAMPAIGN_OBJECT_TEXT_BUFFER_H
