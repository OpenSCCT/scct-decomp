// versus_mgm_list_draw_line.cpp -- draws one line of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_draw_state.h"
#include "versus_mgm_inlines.h"


// MgmList::DrawLine
void MgmList::DrawLine(INT Line, const MgmPositionKeyframe &Position)
{
    if (Line >= Lines.size())
        return;
    if (bWholeLine && Item.Area && Lines.size() > 0)
        Item.Area->SetTime(Lines[Line].Time, false);
    DrawnLine = Line;
    GMgmRenderState->PushPosition(Position);
    GMgmRenderState->TextOverride = Lines[Line].Text;
    if (Columns.empty()) {
        GMgmRenderState->PushDepth();
        Item.Area->Render();
        GMgmRenderState->PopDepth();
    } else {
        GMgmRenderState->PushDepth();
        MgmArea *Area = Item.Area;
        for (INT i = 0; i < (INT)Area->Children.size(); i++) {
            std::vector<MgmId, MagmaAllocator<MgmId> >::iterator It = Columns.begin();
            std::vector<MgmTextSpan, MagmaAllocator<MgmTextSpan> >::iterator Span
                = Lines[Line].Spans.begin();
            MgmTextLine &Entry = Lines[Line];
            INT Index = 0;

            for (; It != Columns.end(); ++It, ++Span, ++Index) {
                if (It->Value == Area->GetElement(i)->GetId().Value)
                    goto Found;
            }
            GMgmRenderState->TextOverride = Entry.Text;
            Area->GetElement(i)->Draw();
            continue;

Found:
            GMgmRenderState->TextOverride = Span->Text;
            GMgmRenderState->MaterialOverride = Span->Material;
            if (!bWholeLine)
                TickElement(Line, Index, i);
            Area->GetElement(i)->Draw();
            GMgmRenderState->TextOverride = 0;
            GMgmRenderState->MaterialOverride = 0;
        }
        GMgmRenderState->PopDepth();
    }
    GMgmRenderState->TextOverride = 0;
    GMgmRenderState->PopPosition();
}
