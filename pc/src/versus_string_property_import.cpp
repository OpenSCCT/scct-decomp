// versus_string_property_text.cpp -- reading a string property from text
#include "versus_property_text.h"

const TCHAR *ReadToken(const TCHAR *Buffer, TCHAR *String, INT MaxLen, UBOOL DottedNames);

class UStrProperty : public UProperty {
public:
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
};

// UStrProperty::ImportText
const TCHAR *UStrProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    if (!(PortFlags & PPF_Delimited)) {
        *(FString *)Data = Buffer;
    } else {
        TCHAR Temp[4096];
        Buffer = ReadToken(Buffer, Temp, 4096, 0);
        if (!Buffer)
            return 0;
        *(FString *)Data = Temp;
    }
    return Buffer;
}
