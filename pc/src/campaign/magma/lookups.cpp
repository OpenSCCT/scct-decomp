// lookups.cpp -- what the types of contents have in common, the name tables, and the links between the
// objects of a loaded package
#include "lookups.h"
#include "list_content.h"
#include "package.h"
#include "text.h"
#include <algorithm>
#include <string.h>

namespace magma {

enum { NameTables = 17, NamesPerTable = 30 };

extern const char *nameTables[NameTables][NamesPerTable];
extern const int nameCounts[NameTables];

// IsWidget
bool IsWidget(const Child *child)
{
    switch (child->content->GetType()) {
    case CONTENT_AreaInst:
    case CONTENT_AutonomousAreaInst:
    case CONTENT_Image:
    case CONTENT_RectShape:
    case CONTENT_Text:
    case CONTENT_Placeholder:
        return false;
    case CONTENT_ButtonInst:
    case CONTENT_CheckBoxInst:
    case CONTENT_RadioButtonInst:
    case CONTENT_EditBox:
    case CONTENT_List:
    case CONTENT_Slider:
        return true;
    default:
        return false;
    }
}

// IsCheckButton
bool IsCheckButton(const Child *child)
{
    switch (child->content->GetType()) {
    case CONTENT_AreaInst:
    case CONTENT_AutonomousAreaInst:
    case CONTENT_ButtonInst:
    case CONTENT_Image:
    case CONTENT_RectShape:
    case CONTENT_Text:
    case CONTENT_EditBox:
    case CONTENT_List:
    case CONTENT_Placeholder:
    case CONTENT_Slider:
        return false;
    case CONTENT_CheckBoxInst:
    case CONTENT_RadioButtonInst:
        return true;
    default:
        return false;
    }
}

// IsRadioButton
bool IsRadioButton(const Child *child)
{
    switch (child->content->GetType()) {
    case CONTENT_AreaInst:
    case CONTENT_AutonomousAreaInst:
    case CONTENT_ButtonInst:
    case CONTENT_CheckBoxInst:
    case CONTENT_Image:
    case CONTENT_RectShape:
    case CONTENT_Text:
    case CONTENT_EditBox:
    case CONTENT_List:
    case CONTENT_Placeholder:
    case CONTENT_Slider:
        return false;
    case CONTENT_RadioButtonInst:
        return true;
    default:
        return false;
    }
}

// IsShape
bool IsShape(const Child *child)
{
    switch (child->content->GetType()) {
    case CONTENT_Image:
    case CONTENT_RectShape:
    case CONTENT_Text:
        return true;
    default:
        return false;
    }
}

// GetName
const char *GetName(int table, int value)
{
    return nameTables[table][value];
}

// FindName
int FindName(int table, const char *name)
{
    for (int i = 0; i < nameCounts[table]; ++i) {
        if (_stricmp(name, nameTables[table][i]) == 0)
            return i;
    }
    return -1;
}

// HasPositionKeyframe
bool HasPositionKeyframe(int type)
{
    switch (type) {
    case CONTENT_AreaInst:
    case CONTENT_AutonomousAreaInst:
    case CONTENT_ButtonInst:
    case CONTENT_CheckBoxInst:
    case CONTENT_RadioButtonInst:
    case CONTENT_EditBox:
    case CONTENT_List:
    case CONTENT_Slider:
        return true;
    case CONTENT_Image:
    case CONTENT_RectShape:
    case CONTENT_Text:
    case CONTENT_Placeholder:
        return false;
    default:
        return false;
    }
}

// HasRectKeyframe
bool HasRectKeyframe(int type)
{
    switch (type) {
    case CONTENT_AreaInst:
    case CONTENT_AutonomousAreaInst:
    case CONTENT_ButtonInst:
    case CONTENT_CheckBoxInst:
    case CONTENT_RadioButtonInst:
    case CONTENT_EditBox:
    case CONTENT_List:
    case CONTENT_Slider:
        return false;
    case CONTENT_Image:
    case CONTENT_RectShape:
    case CONTENT_Text:
    case CONTENT_Placeholder:
        return true;
    default:
        return false;
    }
}

// FindPackage
Package *FindPackage(const PackageList &packages, const char *name)
{
    for (PackageList::const_iterator it = packages.begin(); it != packages.end(); ++it) {
        if (_stricmp((*it)->name.c_str(), name) == 0)
            return *it;
    }
    return 0;
}

// FindMaterialPackage
Package *FindMaterialPackage(const PackageList &packages, Package *package, Material *material)
{
    if (package
        && std::find(package->materials.begin(), package->materials.end(), material) != package->materials.end())
        return package;
    for (PackageList::const_iterator it = packages.begin(); it != packages.end(); ++it) {
        Package *other = *it;
        if (other != package
            && std::find(other->materials.begin(), other->materials.end(), material) != other->materials.end())
            return *it;
    }
    return 0;
}

// FindFontPackage
Package *FindFontPackage(const PackageList &packages, Package *package, Font *font)
{
    if (package && std::find(package->fonts.begin(), package->fonts.end(), font) != package->fonts.end())
        return package;
    for (PackageList::const_iterator it = packages.begin(); it != packages.end(); ++it) {
        Package *other = *it;
        if (other != package && std::find(other->fonts.begin(), other->fonts.end(), font) != other->fonts.end())
            return *it;
    }
    return 0;
}

// LinkNeighbors finds the neighbors of an area's widgets by their numbers.
void LinkNeighbors(Area *area)
{
    for (int i = 0; i < area->GetChildCount(); ++i) {
        if (IsWidget(area->children[i])) {
            Widget *widget = static_cast<Widget *>(area->children[i]);
            for (int direction = 0; direction < DIRECTION_Count; ++direction) {
                if (widget->neighborIds[direction].value)
                    widget->neighbors[direction] = static_cast<Widget *>(area->FindChild(widget->neighborIds[direction]));
            }
        }
    }
}

// LinkSliders finds the sliders that scroll the texts and lists of an area.
void LinkSliders(Area *area)
{
    for (int i = 0; i < area->GetChildCount(); ++i) {
        Scrollable *scrollable = 0;
        switch (area->children[i]->content->GetType()) {
        case CONTENT_Text:
            scrollable = static_cast<Text *>(area->children[i]->content);
            break;
        case CONTENT_List:
            scrollable = static_cast<List *>(area->children[i]->content);
            break;
        }
        if (scrollable && scrollable->GetSliderId().value)
            scrollable->SetSlider(area->FindChild(scrollable->GetSliderId()));
    }
}

// SelectDefaultWidget
void SelectDefaultWidget(Page *page)
{
    bool found = false;
    Widget *firstEnabled = 0;
    page->focused = 0;
    for (int i = 0; i < page->GetChildCount(); ++i) {
        if (IsWidget(page->children[i])) {
            Widget *widget = static_cast<Widget *>(page->children[i]);
            if (widget->isDefault && !found && widget->enabled) {
                page->focused = widget;
                found = true;
            }
            if (!firstEnabled && widget->enabled)
                firstEnabled = widget;
        }
    }
    if (!found && firstEnabled)
        page->focused = firstEnabled;
    if (page->focused) {
        for (int i = 0; i < page->GetChildCount(); ++i) {
            if (IsWidget(page->children[i])) {
                Widget *widget = static_cast<Widget *>(page->children[i]);
                if (widget != page->focused && widget->focused && widget->enabled)
                    widget->EndFocus();
            }
        }
        page->focused->BeginFocus();
    }
}

} // namespace magma
