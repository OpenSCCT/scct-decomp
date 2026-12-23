// versus_magma_image_load.cpp -- finds the engine texture of an image of a Magma page
//
// Class and member names of the Magma library are invented; they follow their roles.
#include "versus_build.h"
#include "versus_magma_text.h"
#include "versus_magma_image_load.h"

// FAKEMATCH: the original is the class template of <sstream> itself. Retail calls the constructor
// (0x1512a0) where this build expands it; members without bodies here keep the calls.
template <>
class std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >
    : public std::basic_ostream<char, std::char_traits<char> > {
public:
    explicit basic_ostringstream(std::ios_base::openmode Mode = std::ios_base::out);
    virtual ~basic_ostringstream();
    MagmaString str() const;

private:
    char Buffer[0x48];
};

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);

// FMagmaImage::Load
// The texture is in the package "<page>_mgm"; its group is made from the folders of the path and
// its name from the file name.
void FMagmaImage::Load(MgmPackage *Page, const char *Directory, const char *FileName)
{
    MagmaStringStream Package;
    Package << Page->Name << "_mgm";

    MagmaString Text(FileName);
    INT i = Text.size() - 1;
    while (i > 0 && Text[i] != '\\') {
        if (Text[i] == '.')
            Text[i] = 0;
        i--;
    }
    MagmaString Name(Text.begin() + i + 1, Text.end());

    Text[i] = 0;
    INT End = i;
    while (i > 0) {
        if (Text[i] == '\\')
            Text[i] = '_';
        i--;
    }
    MagmaString Group(Text.begin() + i + 1, Text.begin() + End);

    MagmaStringStream Full;
    if (Group.empty())
        Full << Package.str() << '.' << Name;
    else
        Full << Package.str() << '.' << Group << '.' << Name;

    UTexture *Texture = Cast<UTexture>(UObject::StaticLoadObject(UTexture::StaticClass(), 0,
        appFromAnsi(Full.str().c_str()), 0, 2, 0));
    if (Texture)
        SetMaterial(Texture);
}
