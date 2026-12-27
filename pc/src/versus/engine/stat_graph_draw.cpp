// stat_graph_draw.cpp -- drawing the statistics graph over the viewport
#include "stat_graph_render.h"

// FStatGraph::Render, 0x135050: draws every shown line, scaled to the range of all lines when
// bLockScale is set and to its own range otherwise.
void FStatGraph::Render(UViewport *Viewport, FRenderInterface *RI)
{
    if (bHideGraph)
        return;

    INT i = 0;
    while (i < GetData.Num()) {
        INT Stat = GetData(i);
        AddDataPoint(GStats.Integers.FullDescriptions(Stat),
                     (FLOAT)GStats.Integers.Previous(Stat) * 1000.f * GSecondsPerCycle, 1);
        i++;
    }
    if (Lines.Num() == 0)
        return;

    FCanvasUtil CanvasUtil(&Viewport->RenderTarget, RI);
    UCanvas *Canvas = Viewport->Canvas;
    Canvas->SetClip(0, 0, Viewport->SizeX, Viewport->SizeY);

    static UConstantColor *BackgroundColor = 0;
    static UFinalBlend *Background = 0;
    if (!BackgroundColor) {
        BackgroundColor = static_cast<UConstantColor *>(
            ConstructObject(&UConstantColor::PrivateStaticClass, UObject::GObjTransientPkg));
        GGlobalTempObjects->AddReference((UObject **)&BackgroundColor);
    }
    if (!Background) {
        Background = static_cast<UFinalBlend *>(
            ConstructObject(&UFinalBlend::PrivateStaticClass, UObject::GObjTransientPkg));
        GGlobalTempObjects->AddReference((UObject **)&Background);
    }
    BackgroundColor->Color = FColor(BackgroundAlpha, BackgroundAlpha, BackgroundAlpha);
    Background->Material = BackgroundColor;
    Background->FrameBufferBlending = FB_Modulate;

    Canvas->DrawTile(Background, XPos - 12.f, YPos + 12.f, XSize + 24.f, -(YSize + 24.f),
                     0.f, 0.f, 0.f, 0.f, 1.f, FColor(128, 128, 128));
    if (!bHideKey)
        Canvas->DrawTile(Background, XPos + XSize + 20.f, YPos + 12.f, 124.f,
                         -(YSize + 24.f), 0.f, 0.f, 0.f, 0.f, 1.f, FColor(128, 128, 128));

    FLOAT ZeroY = YPos - (ZeroYRatio * YSize);
    CanvasUtil.DrawLine(XPos, YPos, XPos, YPos - YSize, FColor(255, 255, 255));
    CanvasUtil.DrawLine(XPos, ZeroY, XPos + XSize, ZeroY, FColor(255, 255, 255));

    UBOOL bFilter = FilterString.Len() > 0;
    FLOAT ValueRange[2] = {0.f, 0.f}; // the lowest and the highest value of all shown lines
    if (bLockScale) {
        for (INT i = 0; i < Lines.Num(); i++) {
            FStatGraphLine &Line = Lines(i);
            if (Line.bHideLine)
                continue;
            if (bFilter && Line.LineName.Caps().InStr(*FilterString.Caps()) == -1)
                continue;
            ValueRange[0] = Min(ValueRange[0], Line.YRange[0]);
            ValueRange[1] = Max(ValueRange[1], Line.YRange[1]);
        }
    }

    INT NumKeys = 0;
    for (INT i = 0; i < Lines.Num(); i++) {
        FStatGraphLine &Line = Lines(i);
        if (Line.bHideLine)
            continue;
        if (bFilter && Line.LineName.Caps().InStr(*FilterString.Caps()) == -1)
            continue;

        if (!bHideKey) {
            TCHAR Text[1024];
            appSprintf(Text, L"%s: %f", *Line.LineName, Line.YRange[1]);
            Canvas->CurX = XPos + XSize + 32.f;
            Canvas->CurY = YPos - YSize + NumKeys * 10;
            Canvas->DrawColor = Line.LineColor.Brighten(0.5f);
            Canvas->WrappedPrintf(Canvas->SmallFont, 0, Text);
        }

        FLOAT LowScale = 1000000000.f;
        FLOAT HighScale = 1000000000.f;
        if (bLockScale) {
            if (Line.YRange[0] < -0.001f)
                LowScale = -((ZeroYRatio * YSize) / ValueRange[0]);
            if (Line.YRange[1] > 0.001f)
                HighScale = ((1.f - ZeroYRatio) * YSize) / ValueRange[1];
        } else {
            if (Line.YRange[0] < -0.001f)
                LowScale = -((ZeroYRatio * YSize) / Line.YRange[0]);
            if (Line.YRange[1] > 0.001f)
                HighScale = ((1.f - ZeroYRatio) * YSize) / Line.YRange[1];
        }
        FLOAT Scale = Min(LowScale, HighScale);

        INT DataPos = Line.WritePos - 1;
        if (DataPos == -1)
            DataPos = 255;
        INT LastPos = DataPos;
        FLOAT X = XPos + XSize;
        FLOAT LastX = X;
        while (X > XPos && DataPos != Line.WritePos) {
            FLOAT Y = Scale * Line.DataHistory(DataPos);
            FLOAT LastY = Scale * Line.DataHistory(LastPos);
            CanvasUtil.DrawLine(X, ZeroY - Y, LastX, ZeroY - LastY, Line.LineColor);
            LastX = X;
            X -= XSize / XRange;
            LastPos = DataPos;
            DataPos--;
            if (DataPos == -1)
                DataPos = 255;
        }
        NumKeys++;
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_135050(FStatGraph *Graph, UViewport *Viewport, FRenderInterface *RI)
{
    Escape(&GMalloc);
    Escape(&GStats);
    Escape(&GSecondsPerCycle);
    Escape(&UObject::GObjTransientPkg);
    Escape(&GGlobalTempObjects);
    Escape(&GError);
    Graph->Render(Viewport, RI);
}
