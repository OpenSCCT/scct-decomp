// versus_mgm_font_load.cpp -- loads a Magma font from its file

#include "versus_mgm_heap.h"
#include "versus_mgm_fonts.h"

// MgmFont::Load
bool MgmFont::Load(const char *Folder, const char *InName, MgmPackage *Package)
{
    if (Folder && InName) {
        SetName(InName);
        MagmaString Path = MagmaString(Folder) + InName + ".mft";
        MgmStream *Stream = GetMgmHost()->CreateStream();
        if (!Stream)
            return false;
        if (!Stream->Open(Path.c_str())) {
            delete Stream;
            return false;
        }
        INT Version = 0;
        if (!Read(Stream, Version)) {
            Stream->Close();
            delete Stream;
            return false;
        }
        Stream->Close();
        delete Stream;
        if (Version >= 130 && !LoadPages(Folder, Package))
            return false;
        if (!CreateTextures())
            return false;
        ReleasePageData();
        return true;
    }
    return false;
}
