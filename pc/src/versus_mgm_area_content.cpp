// versus_mgm_area_content.cpp -- the content that shows another area, and its button variant

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include "versus_mgm_inlines.h"
#include "versus_mgm_draw_state.h"
#include "versus_mgm_files.h"

// MgmStateArea::SetState
void MgmStateArea::SetState(INT State, bool bUpdate, bool bPlay)
{
    FLOAT Seconds = GetStateTime(State);
    if (Seconds != GetTime() && bPlay)
        SetPlaying(true);
    SetTime(Seconds, bUpdate);
}

// MgmAreaLink::SetArea
void MgmAreaLink::SetArea(MgmPackage *InPackage, MgmArea *InArea)
{
    Package = InPackage;
    Area = InArea;
    if (Names) {
        Names->PackageName = InPackage ? InPackage->Name : MagmaString("");
        Names->AreaId = InArea ? InArea->GetId() : MgmId();
    }
}

// MgmButtonContent::Draw
void MgmButtonContent::Draw()
{
    if (Link.Area)
        Link.Area->SetTime(Time, false);
    MgmAreaContent::Draw();
}

// MgmButtonContent::GetBounds
MgmImageRegion &MgmButtonContent::GetBounds(MgmImageRegion &Bounds)
{
    if (Link.Area)
        Link.Area->SetTime(Time, false);
    return MgmAreaContent::GetBounds(Bounds);
}

// MgmButtonContent::OnStateChanged
void MgmButtonContent::OnStateChanged(MgmWidget &Widget, INT)
{
    MgmStateArea *Area = (MgmStateArea *)Link.Area;
    if (Area && (Area->GetType() == MGMAREA_Button || Area->GetType() == MGMAREA_CheckBox)) {
        Area->SetState(Widget.GetState(), true, Link.Timing->GetsPlaying());
        Time = Area->GetTime();
        bPlaying = Area->Playing;
    }
}

// MgmButtonContent::MgmButtonContent
MgmButtonContent::MgmButtonContent()
    : Time(0.0f), bPlaying(true), bTakesInput(true)
{
}

// MgmAreaContent::SetOverrides
void MgmAreaContent::SetOverrides(MgmChild *Child)
{
    MgmTextMap::iterator Text = Texts.find(Child->GetId());
    if (Text != Texts.end())
        GMgmRenderState->TextOverride = Text->second.c_str();
    else
        GMgmRenderState->TextOverride = DefaultText;
    MgmMaterialMap::iterator Material = Materials.find(Child->GetId());
    if (Material != Materials.end())
        GMgmRenderState->MaterialOverride = Material->second;
    else
        GMgmRenderState->MaterialOverride = DefaultMaterial;
}

// MgmAreaContent::Draw
void MgmAreaContent::Draw()
{
    if (Link.Area) {
        MgmPositionKeyframe Position;
        GMgmRenderState->Combine(Position, *Keyframe);
        GMgmRenderState->PushPosition(Position);
        GMgmRenderState->PushDepth();
        GMgmRenderState->PushColor();
        GMgmRenderState->MultiplyColor(FMagmaColor(Keyframe->StateColor));
        INT Count = Link.Area->Children.size();
        for (INT i = 0; i < Count; i++) {
            MgmChild *Child = Link.Area->Children[i];
            SetOverrides(Child);
            Child->Draw();
            ClearOverrides();
        }
        GMgmRenderState->PopColor();
        GMgmRenderState->PopPosition();
        GMgmRenderState->PopDepth();
    }
}

#define Min(A, B) ((A) < (B) ? (A) : (B))
#define Max(A, B) ((A) > (B) ? (A) : (B))

// MgmAreaContent::GetBounds
MgmImageRegion &MgmAreaContent::GetBounds(MgmImageRegion &Bounds)
{
    if (Link.Area) {
        Bounds.Left = Bounds.Right = Bounds.Top = Bounds.Bottom = 0;
        MgmImageRegion ChildBounds;
        for (INT i = 0; i < (INT)Link.Area->Children.size(); i++) {
            MgmChild *Child = Link.Area->Children[i];
            SetOverrides(Child);
            Child->Content->GetBounds(ChildBounds);
            Bounds.Left = Min(Bounds.Left, ChildBounds.Left);
            Bounds.Right = Max(Bounds.Right, ChildBounds.Right);
            Bounds.Top = Min(Bounds.Top, ChildBounds.Top);
            Bounds.Bottom = Max(Bounds.Bottom, ChildBounds.Bottom);
            ClearOverrides();
        }
        const MgmPositionKeyframe *Origin = (const MgmPositionKeyframe *)Keyframe;
        Bounds.Translate(Origin->Position.X, Origin->Position.Y);
    }
    return Bounds;
}

// MgmAreaContent::MgmAreaContent
MgmAreaContent::MgmAreaContent()
    : DefaultMaterial(0), DefaultText(0), bNamedText(false)
{
    Keyframe = new MgmPositionKeyframe;
}
