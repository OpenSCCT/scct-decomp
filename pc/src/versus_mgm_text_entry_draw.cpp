// versus_mgm_text_entry_draw.cpp -- draws a text entry of the Magma library and its caret

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// FMagmaColor::FMagmaColor: splits a packed color, lowest byte blue. The program keeps the copy
// at 0x154290.
inline FMagmaColor::FMagmaColor(DWORD Color)
{
    const FLOAT Scale = 1.0f / 255.0f;
    B = (FLOAT)(Color & 0xff) * Scale;
    G = (FLOAT)((Color >> 8) & 0xff) * Scale;
    R = (FLOAT)((Color >> 16) & 0xff) * Scale;
    A = (FLOAT)(Color >> 24) * Scale;
}

// GetStateColor: the color a keyframe gives its element.
inline DWORD GetStateColor(const MgmKeyframe &Keyframe)
{
    return Keyframe.StateColor;
}

// GetFont: the font a label is written with.
inline MgmFont *GetFont(const MgmLabel &Label)
{
    return Label.Font;
}

// MgmTextEntry::Draw
void MgmTextEntry::Draw()
{
    if (Background.Area) {
        Background.Area->SetTime(Time, 0);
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
                MgmLabel *Label = (MgmLabel *)Child->Content;
                FLOAT Scale = Label->GetScale();
                Position.Position.X
                    += GetFont(*Label)->GetTextWidth(Text.substr(0, CaretIndex).c_str()) * Scale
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
