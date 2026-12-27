// widget_access.h -- reaching the widgets of a page by name
//
// Each function does nothing without a page. The names are invented.
#ifndef CAMPAIGN_MENUS_WIDGET_ACCESS_H
#define CAMPAIGN_MENUS_WIDGET_ACCESS_H

#include "../core/containers.h"
#include "../magma/instances.h"
#include "../magma/list_content.h"
#include "../magma/package.h"
#include "../magma/text.h"

// The names of pages and widgets are looked up as numbers. None gives 0.
inline magma::Area *FindArea(magma::Package *Package, magma::Id Id)                 // 0x1d3f90
{
    return Package->FindArea(Id);
}
inline magma::Area *FindArea(magma::Package *Package, const char *Name)             // 0x1d3fb0
{
    return FindArea(Package, magma::HashName(Name));
}
inline magma::Child *FindChild(magma::Area *Area, magma::Id Id)                     // 0x1d3fa0
{
    return Area->FindChild(Id);
}
inline magma::Child *FindChild(magma::Area *Area, const char *Name)                 // 0x1d3fe0
{
    return FindChild(Area, magma::HashName(Name));
}

// What the widget shows. None gives 0.
magma::Content *FindContent(magma::Area *Area, magma::Id Id);                       // 0x271af0
magma::Content *FindContent(magma::Area *Area, const char *Name);                   // 0x271cc0
bool SetWidgetEnabled(magma::Area *Area, magma::Id Id, bool bEnabled);              // 0x271b10
bool SetWidgetEnabled(magma::Area *Area, const char *Name, bool bEnabled);          // 0x271cf0
bool FocusWidget(magma::Page *Page, magma::Id Id);                                  // 0x271b40
bool FocusWidget(magma::Page *Page, const char *Name);                              // 0x271d30
bool SetWidgetFocused(magma::Page *Page, magma::Widget *Widget, bool bFocused);     // 0x271b70
bool IsFocused(const magma::Page *Page, const magma::Widget *Widget);               // 0x271bc0
bool IsFocused(const magma::Page *Page, magma::Id Id);                              // 0x271d70
bool IsFocused(const magma::Page *Page, const char *Name);                          // 0x271da0
UBOOL HasName(const magma::Page *Page, const char *Name);                           // 0x271bf0
UBOOL HasName(const magma::Child *Child, const char *Name);                         // 0x271c20
UBOOL HasName(const magma::Widget *Widget, const char *Name);                       // 0x271c50
// Takes the handlers of the page, its widgets and its children away.
void RemoveAllHandlers(magma::Page *Page);                                          // 0x271ee0
// Some lists keep a number of their own with each line, in the place of a material that they never show.
inline INT GetLineNumber(const magma::List *List, short Line)
{
    return (INT)List->lines[Line].material;
}
inline void SetLineNumber(magma::List *List, short Line, INT Number)
{
    List->lines[Line].material = (magma::Material *)Number;
}
inline INT AddNumberedLine(magma::List *List, const TCHAR *Text, INT Number)
{
    return List->AddLine(Text, (magma::Material *)Number);
}
// Gives a widget the text of a key in a localization file. The function by name writes it in capitals.
bool SetWidgetText(magma::Area *Area, magma::Id Id, const TCHAR *Section, const TCHAR *Key, const TCHAR *File,
                   bool bCapitals);                                                 // 0x271f10
bool SetWidgetText(magma::Area *Area, const char *Name, const TCHAR *Section, const TCHAR *Key,
                   const TCHAR *File, bool bUnused);                                // 0x2721a0

// Looks a text up and tells whether the file has it. The other lookups are in core/app_text.h.
UBOOL Localize(const TCHAR *Section, const TCHAR *Key, FString &Result, const TCHAR *Package, const TCHAR *LangExt,
               UBOOL Option6, UBOOL Option7);                                       // 0x3cee70

#endif // CAMPAIGN_MENUS_WIDGET_ACCESS_H
