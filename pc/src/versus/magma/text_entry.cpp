// text_entry.cpp -- the content the player types a text into
#include "heap.h"
#include "contents.h"
#include "fonts.h"
#include "draw_colors.h"

// GetFont: the font a label is written with.
inline MgmFontBase *GetFont(const MgmText &Label)
{
    return Label.Font;
}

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

// MgmTextEntry::Draw
void MgmTextEntry::Draw()
{
    if (Background.Area) {
        Background.Area->SetTime(Time, false);
        const MgmPositionKeyframe &Origin = *(const MgmPositionKeyframe *)Keyframe;
        GMgmRenderState->PushPosition(Origin);
        GMgmRenderState->PushDepth();
        GMgmRenderState->PushColor();
        GMgmRenderState->MultiplyColor(FMagmaColor(GetStateColor(Origin)));
        GMgmRenderState->TextOverride = Text.c_str();
        Background.Area->Render();
        GMgmRenderState->TextOverride = 0;
        GMgmRenderState->PopColor();
        GMgmRenderState->PopDepth();
        GMgmRenderState->PopPosition();
        if (Caret.Area) {
            MgmPositionKeyframe Position(Origin);
            MgmChild *Child = FindLabel();
            if (Child) {
                MgmText *Label = (MgmText *)Child->Content;
                FLOAT Scale = Label->GetScale();
                Position.Position.X
                    += GetFont(*Label)->GetLineWidth(Text.substr(0, CaretIndex).c_str()) * Scale
                    + Label->GetIndent(Text.c_str());
                Position.Position.Y += GetFont(*Label)->LineHeight * Scale;
            }
            GMgmRenderState->PushPosition(Position);
            GMgmRenderState->PushDepth();
            GMgmRenderState->PushColor();
            GMgmRenderState->MultiplyColor(FMagmaColor(GetStateColor(Position)));
            Caret.Area->Render();
            GMgmRenderState->PopColor();
            GMgmRenderState->PopDepth();
            GMgmRenderState->PopPosition();
        }
    }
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

// MgmTextEntry::OnKeyDown
bool MgmTextEntry::OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    bool bHandled = Widget.KeyDown(Event);
    if (Event.Key == MGMKEY_None) {
        if (Text.length() < Limit || Limit == 0)
            Text.insert(Text.begin() + CaretIndex++, Event.Character);
        return true;
    }
    switch (Event.Key) {
    case MGMKEY_Enter:
        Widget.Press();
        EndEdit(false);
        CaretIndex = Text.length();
        Widget.MoveFocus(MGMDIR_Down);
        return true;
    case MGMKEY_Escape:
    case MGMKEY_CancelButton:
        Widget.Cancel();
        EndEdit(true);
        CaretIndex = Text.length();
        return true;
    case MGMKEY_Left:
        if (CaretIndex > 0)
            --CaretIndex;
        return true;
    case MGMKEY_Right:
        if (CaretIndex < Text.length())
            ++CaretIndex;
        return true;
    case MGMKEY_Up:
        if (Widget.MoveFocus(MGMDIR_Up) != &Widget) {
            EndEdit(false);
            CaretIndex = Text.length();
        }
        return true;
    case MGMKEY_Down:
        if (Widget.MoveFocus(MGMDIR_Down) != &Widget) {
            EndEdit(false);
            CaretIndex = Text.length();
        }
        return true;
    case MGMKEY_Home:
        if (CaretIndex > 0)
            CaretIndex = 0;
        return true;
    case MGMKEY_End:
        if (CaretIndex < Text.length())
            CaretIndex = Text.length();
        return true;
    case MGMKEY_Backspace:
        if (CaretIndex > 0)
            Text.erase(Text.begin() + --CaretIndex);
        return true;
    case MGMKEY_Delete:
        if (CaretIndex < Text.length())
            Text.erase(Text.begin() + CaretIndex);
        return true;
    }
    return bHandled;
}
