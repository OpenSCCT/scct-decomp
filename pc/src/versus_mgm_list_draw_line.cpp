// versus_mgm_list_draw_line.cpp -- draws one line of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_list.h"

// The drawing state: the stack of positions, the depth levels, and the text and color that replace
// those of the element being drawn.
class MgmRenderState {
public:
    void PushPosition(const MgmPositionKeyframe &Position);
    void PopPosition();
    void PushLevel();
    void PopLevel();

    BYTE unk_0[0xa4];
    INT Text, Color;
};

extern MgmRenderState *GMgmRenderState;

// MgmList::DrawLine
void MgmList::DrawLine(INT Line, const MgmPositionKeyframe &Position)
{
    if (Line >= Lines.size())
        return;
    if (bWholeLine && Item.Area && Lines.size() > 0)
        Item.Area->SetTime(Lines[Line].Time, 0);
    DrawnLine = Line;
    GMgmRenderState->PushPosition(Position);
    GMgmRenderState->Text = Lines[Line].Text;
    if (Columns.empty()) {
        GMgmRenderState->PushLevel();
        Item.Area->Render();
        GMgmRenderState->PopLevel();
    } else {
        GMgmRenderState->PushLevel();
        MgmArea *Area = Item.Area;
        for (INT i = 0; i < (INT)Area->Elements.size(); i++) {
            std::vector<MgmId, MagmaAllocator<MgmId> >::iterator It = Columns.begin();
            std::vector<MgmTextSpan, MagmaAllocator<MgmTextSpan> >::iterator Span
                = Lines[Line].Spans.begin();
            MgmTextLine &Entry = Lines[Line];
            INT Index = 0;

            for (; It != Columns.end(); ++It, ++Span, ++Index) {
                if (It->Value == Area->GetElement(i)->GetId().Value)
                    goto Found;
            }
            GMgmRenderState->Text = Entry.Text;
            Area->GetElement(i)->Draw();
            continue;

Found:
            GMgmRenderState->Text = Span->Text;
            GMgmRenderState->Color = Span->Color;
            if (!bWholeLine)
                TickElement(Line, Index, i);
            Area->GetElement(i)->Draw();
            GMgmRenderState->Text = 0;
            GMgmRenderState->Color = 0;
        }
        GMgmRenderState->PopLevel();
    }
    GMgmRenderState->Text = 0;
    GMgmRenderState->PopPosition();
}
