// widget_access.cpp -- reaching the widgets of a page by name
#include "widget_access.h"
#include "../core/app_text.h"

// FindContent, by number
magma::Content *FindContent(magma::Area *Area, magma::Id Id)
{
    if (Area) {
        magma::Child *Child = Area->FindChild(Id);
        if (Child)
            return Child->content;
    }
    return 0;
}

// SetWidgetEnabled, by number
bool SetWidgetEnabled(magma::Area *Area, magma::Id Id, bool bEnabled)
{
    if (!Area)
        return false;
    magma::Widget *Widget = (magma::Widget *)Area->FindChild(Id);
    if (Widget)
        Widget->SetEnabled(bEnabled);
    return true;
}

// FocusWidget, by number
bool FocusWidget(magma::Page *Page, magma::Id Id)
{
    if (!Page)
        return false;
    Page->SetFocused((magma::Widget *)Page->FindChild(Id));
    return true;
}

// SetWidgetFocused: the widget that had the focus loses it in both cases
bool SetWidgetFocused(magma::Page *Page, magma::Widget *Widget, bool bFocused)
{
    if (!Widget)
        return false;
    if (!Page)
        return false;
    if (Page->focused) {
        Page->focused->SetFocused(false);
        Page->focused->EndFocus();
    }
    if (bFocused) {
        Widget->BeginFocus();
        Page->focused = Widget;
    }
    return true;
}

// IsFocused: tells whether a page gives its keys to a widget. The name is invented.
bool IsFocused(const magma::Page *Page, const magma::Widget *Widget)
{
    if (!Widget)
        return false;
    if (!Page)
        return false;
    return Page->focused == Widget;
}

// HasName, for a page
UBOOL HasName(const magma::Page *Page, const char *Name)
{
    if (!Page)
        return 0;
    return Page->GetId() == magma::HashName(Name) ? 1 : 0;
}

// HasName, for a child
UBOOL HasName(const magma::Child *Child, const char *Name)
{
    if (!Child)
        return 0;
    return Child->GetId() == magma::HashName(Name) ? 1 : 0;
}

// HasName, for a widget
UBOOL HasName(const magma::Widget *Widget, const char *Name)
{
    if (!Widget)
        return 0;
    return Widget->GetId() == magma::HashName(Name) ? 1 : 0;
}

// FindContent, by name
magma::Content *FindContent(magma::Area *Area, const char *Name)
{
    return FindContent(Area, magma::HashName(Name));
}

// SetWidgetEnabled, by name
bool SetWidgetEnabled(magma::Area *Area, const char *Name, bool bEnabled)
{
    return SetWidgetEnabled(Area, magma::HashName(Name), bEnabled);
}

// FocusWidget, by name
bool FocusWidget(magma::Page *Page, const char *Name)
{
    return FocusWidget(Page, magma::HashName(Name));
}

// IsFocused, by number
bool IsFocused(const magma::Page *Page, magma::Id Id)
{
    return IsFocused(Page, (const magma::Widget *)Page->FindChild(Id));
}

// IsFocused, by name
bool IsFocused(const magma::Page *Page, const char *Name)
{
    return IsFocused(Page, magma::HashName(Name));
}

// RemoveAllHandlers
void RemoveAllHandlers(magma::Page *Page)
{
    if (Page) {
        Page->RemoveWidgetHandlers();
        Page->RemoveDrawHandlers();
        Page->RemoveHandlers();
    }
}

// SetWidgetText, by number
bool SetWidgetText(magma::Area *Area, magma::Id Id, const TCHAR *Section, const TCHAR *Key, const TCHAR *File,
                   bool bCapitals)
{
    if (Area) {
        magma::Child *Child = Area->FindChild(Id);
        if (Child) {
            magma::Content *Content = Child->content;
            if (Content) {
                FString Text;
                Text = Localize(Section, Key, File, 0, 0, 1);
                switch (Content->GetType()) {
                case magma::CONTENT_Text:
                    if (bCapitals)
                        ((magma::Text *)Content)->SetText(*Text.Caps());
                    else
                        ((magma::Text *)Content)->SetText(*Text);
                    break;
                case magma::CONTENT_ButtonInst:
                    if (bCapitals)
                        ((magma::ButtonInst *)Content)->SetDefaultText(*Text.Caps());
                    else
                        ((magma::ButtonInst *)Content)->SetDefaultText(*Text);
                    break;
                case magma::CONTENT_RadioButtonInst:
                    if (bCapitals)
                        ((magma::RadioButtonInst *)Content)->SetDefaultText(*Text.Caps());
                    else
                        ((magma::RadioButtonInst *)Content)->SetDefaultText(*Text);
                    break;
                case magma::CONTENT_CheckBoxInst:
                    if (bCapitals)
                        ((magma::CheckBoxInst *)Content)->SetDefaultText(*Text.Caps());
                    else
                        ((magma::CheckBoxInst *)Content)->SetDefaultText(*Text);
                    break;
                case magma::CONTENT_AreaInst:
                    if (bCapitals)
                        ((magma::AreaInst *)Content)->SetDefaultText(*Text.Caps());
                    else
                        ((magma::AreaInst *)Content)->SetDefaultText(*Text);
                    break;
                }
            }
        }
    }
    return true;
}

// SetWidgetText, by name
bool SetWidgetText(magma::Area *Area, const char *Name, const TCHAR *Section, const TCHAR *Key, const TCHAR *File,
                   bool)
{
    return SetWidgetText(Area, magma::HashName(Name), Section, Key, File, true);
}
