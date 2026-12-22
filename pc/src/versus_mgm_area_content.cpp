// versus_mgm_area_content.cpp -- the content that shows another area, and its button variant

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// MgmStateArea::SetState
void MgmStateArea::SetState(INT State, BYTE Update, bool Play)
{
    FLOAT Seconds = StateFrames[State] * MillisecondsPerFrame * 0.001f;
    if (Seconds != GetTime() && Play)
        SetPlaying(1);
    SetTime(Seconds, Update);
}

// MgmAreaLink::SetArea
void MgmAreaLink::SetArea(MgmFile *InFile, MgmArea *InArea)
{
    File = InFile;
    Area = InArea;
    if (Names) {
        Names->FileName = InFile ? InFile->Name : MagmaString("");
        Names->AreaId = InArea ? InArea->GetId() : MgmId();
    }
}

// MgmButtonContent::Draw
void MgmButtonContent::Draw()
{
    if (Link.Area)
        Link.Area->SetTime(Time, 0);
    MgmAreaContent::Draw();
}

// MgmButtonContent::GetBounds
MgmImageRegion &MgmButtonContent::GetBounds(MgmImageRegion &Bounds)
{
    if (Link.Area)
        Link.Area->SetTime(Time, 0);
    return MgmAreaContent::GetBounds(Bounds);
}

// MgmButtonContent::OnStateChanged
void MgmButtonContent::OnStateChanged(MgmWidget &Widget, INT)
{
    MgmStateArea *Area = (MgmStateArea *)Link.Area;
    if (Area && (Area->GetType() == 2 || Area->GetType() == 3)) {
        Area->SetState(Widget.GetState(), 1, Link.Timing->GetsPlaying());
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
    MgmImageMap::iterator Image = Images.find(Child->GetId());
    if (Image != Images.end())
        GMgmRenderState->ImageOverride = Image->second;
    else
        GMgmRenderState->ImageOverride = DefaultImage;
}

// MgmAreaContent::Draw
void MgmAreaContent::Draw()
{
    if (Link.Area) {
        MgmPositionKeyframe Position;
        GMgmRenderState->CombinePosition(Position, Keyframe);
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
    : DefaultImage(0), DefaultText(0), unk_3c(0)
{
    Keyframe = new MgmPositionKeyframe;
}
