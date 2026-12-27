// font_manager.cpp -- keeps the fonts that packages share
#include "factories.h"
#include <string.h>

namespace magma {

// GetFontManager
FontManager *GetFontManager()
{
    return fontManager;
}

// FontManager::CreateFont
Font *FontManager::CreateFont(int type)
{
    return factory->CreateFont(type);
}

// FontManager::FindFont
FontReference FontManager::FindFont(const char *name) const
{
    for (std::vector<FontReference, Allocator<FontReference> >::const_iterator it = fonts.begin();
         it != fonts.end(); ++it) {
        if (_stricmp((*it)->name, name) == 0)
            return *it;
    }
    return 0;
}

// FontManager::~FontManager
FontManager::~FontManager()
{
    delete factory;
}

// FontManager::SetDirectory
void FontManager::SetDirectory(const String &value)
{
    directory = value;
}

// FontManager::RemoveUnused
void FontManager::RemoveUnused()
{
    std::vector<FontReference, Allocator<FontReference> >::iterator it = fonts.begin();
    while (it != fonts.end()) {
        if ((*it)->references > 1)
            ++it;
        else
            it = fonts.erase(it);
    }
}

// FontManager::FontManager
FontManager::FontManager(FontFactory *inFactory)
    : factory(inFactory)
{
}

// FontManager::LoadFont
FontReference FontManager::LoadFont(const char *name, int type, Package *package)
{
    FontReference font = factory->CreateFont(type);
    if (!font.object || !font->Load(directory.c_str(), name, package))
        return 0;
    fonts.push_back(font);
    return font;
}

// CreateFontManager
void CreateFontManager(FontFactory *factory)
{
    fontManager = new FontManager(factory);
}

// DestroyFontManager
void DestroyFontManager()
{
    delete fontManager;
    fontManager = 0;
}

// FontManager::GetFont
FontReference FontManager::GetFont(const char *name, int type, Package *package)
{
    FontReference font = FindFont(name);
    if (font.object)
        return font;
    return LoadFont(name, type, package);
}

} // namespace magma
