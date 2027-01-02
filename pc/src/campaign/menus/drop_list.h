// drop_list.h -- a list that opens below a button and shows its choice on it
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_DROP_LIST_H
#define CAMPAIGN_MENUS_DROP_LIST_H

#include "page.h"
#include "widget_access.h"

// 0x14 bytes.
class CDropList {
public:
    CDropList() : ListWidget(0), List(0), bShown(false) {}
    ~CDropList()
    {
        ListWidget = 0;
        List = 0;
    }

    // CDropList::Select: takes a line as a click would; class and method names are invented
    void Select(INT Line, CWidgetListener *Listener)
    {
        List->Select(Line, false, false);
        Listener->OnActivate(*ListWidget);
    }
    // CDropList::FindWidgets: looks the list and the button up by name; class and method names are invented
    void FindWidgets(magma::Area *Area, magma::Id ListName, CWidgetListener *Listener, magma::Id ButtonName)
    {
        ListWidget = (magma::Widget *)FindChild(Area, ListName);
        List = (magma::List *)ListWidget->content;
        List->selectsHovered = true;
        Button = (magma::Widget *)FindChild(Area, ButtonName);
        Face = (magma::AreaInst *)Button->content;
    }
    // CDropList::Show: opens or closes the list; class and method names are invented
    void Show(bool bInShown)
    {
        ListWidget->SetVisible(bInShown);
        bShown = bInShown;
    }
    // CDropList::GetLineCount: how many lines the list has; class and method names are invented
    INT GetLineCount() const { return List->GetLineCount(); }
    // CDropList::Fill: gives the list its lines. The button needs two of them. Class and method names are invented
    void Fill(const TArray<FString> &Lines)
    {
        List->Clear();
        for (INT i = 0; i < Lines.Num(); i++)
            List->AddLine(*Lines(i), 0);
        List->SetLineLimit(List->GetLineCount());
        Button->SetEnabled(GetLineCount() > 1);
    }
    // The text of the chosen line, false without lines.
    bool GetText(FString &Text) const;                  // 0x260f20
    // Whether the player can open the list.
    void SetLocked(bool bLocked);                       // 0x25fd60
    // CDropList::SetText: what the button shows; class and method names are invented
    void SetText(const FString &Text) { Face->SetDefaultText(*Text); }

    magma::Widget *ListWidget;      // 0x00
    magma::Widget *Button;          // 0x04
    magma::List *List;              // 0x08
    magma::AreaInst *Face;          // 0x0c
    bool bShown;                    // 0x10
};

#endif // CAMPAIGN_MENUS_DROP_LIST_H
