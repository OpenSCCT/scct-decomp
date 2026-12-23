// versus_mgm_text_entry_draw.cpp -- draws a text entry of the Magma library and its caret

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_draw_colors.h"
#include "versus_mgm_fonts.h"

// GetFont: the font a label is written with.
inline MgmFontBase *GetFont(const MgmText &Label)
{
    return Label.Font;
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
