// versus_mgm_text_entry.cpp -- the content the player types a text into
//
// The destructor of MgmTextEntry is the one the compiler writes.

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_fonts.h"

// MgmTextEntry::Tick
void MgmTextEntry::Tick(FLOAT, FLOAT DeltaSeconds)
{
    if (Background.Area)
        Background.Timing->Advance(&Time, &bPlaying, Background.Area, DeltaSeconds);
    if (Caret.Area)
        Caret.Timing->Start(Caret.Area, Caret.Area->GetTime(), DeltaSeconds);
}

// MgmTextEntry::FindLabel
MgmChild *MgmTextEntry::FindLabel() const
{
    for (INT i = 0; i < (INT)Background.Area->Children.size(); i++) {
        MgmChild *Child = Background.Area->Children[i];
        if (Child->Content->GetType() == MGMCONTENT_Text)
            return Child;
    }
    return 0;
}

// MgmTextEntry::PlaceCaret
void MgmTextEntry::PlaceCaret(MgmWidget &, const MgmPoint &Position)
{
    MgmChild *Child = FindLabel();
    if (Child) {
        MgmText *Label = (MgmText *)Child->Content;
        FLOAT Scale = Label->GetScale();
        const MgmPositionKeyframe *Origin = (const MgmPositionKeyframe *)Keyframe;
        const MgmPositionKeyframe *LabelOrigin = (const MgmPositionKeyframe *)Label->Keyframe;
        INT X = Position.X - LabelOrigin->Position.X - Origin->Position.X
            - Label->GetIndent(Text.c_str());
        INT Width = 0;
        INT Limit = INT(-Label->Font->GetCharacterWidth(' ') * Scale * 0.5f);
        CaretIndex = Text.length();
        if (X >= Limit) {
            for (INT i = 0; i < CaretIndex; i++) {
                MgmFontBase *Font = Label->Font;
                INT CharacterWidth = Font->GetCharacterWidth(Text[i]);
                if ((CharacterWidth * 0.5f + Width) * Scale > X) {
                    CaretIndex = i;
                    break;
                }
                Width += CharacterWidth;
            }
        }
    }
}

// MgmTextEntry::MgmTextEntry
MgmTextEntry::MgmTextEntry()
    : Time(0.0f), bPlaying(true), Limit(0), CaretIndex(0), bEditing(false)
{
    Keyframe = new MgmPositionKeyframe;
}

// MgmTextEntry::OnStateChanged
void MgmTextEntry::OnStateChanged(MgmWidget &Widget, INT)
{
    MgmStateArea *Area = (MgmStateArea *)Background.Area;
    if (Area && (Area->GetType() == MGMAREA_Button || Area->GetType() == MGMAREA_CheckBox)) {
        Area->SetState(Widget.GetState(), true, Background.Timing->GetsPlaying());
        Time = Area->GetTime();
        bPlaying = Area->Playing;
    }
    if (Caret.Area) {
        if (!Caret.Area->Visible && Widget.bFocused)
            Caret.Area->SetTime(0.0f, true);
        Caret.Area->SetVisible(Widget.bFocused, false);
        Caret.Area->SetPlaying(Widget.bFocused && Caret.Timing->GetsPlaying());
    }
    if (Widget.bFocused) {
        if (!bEditing)
            BeginEdit();
    } else if (bEditing) {
        Widget.Press();
        EndEdit(false);
    }
}
