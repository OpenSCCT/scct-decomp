// procedural_lines.cpp -- lines drawn into a procedural texture that go on at the other side of it
#include "procedural_texture_object.h"

// How many lines more a line needs for the edges it crosses
static INT GExtraProceduralLines[16] = { 0, 1, 1, 2, 1, 4, 4, 6, 1, 4, 4, 6, 2, 6, 6, 8 };

// GetLineWraps: finds the edges that a line from (X0, Y0) to (X1, Y1) crosses and returns how many lines that adds.
// The name is invented.
static INT GetLineWraps(BYTE &Flags, FLOAT X0, FLOAT Y0, FLOAT X1, FLOAT Y1)
{
    Flags = 0;
    if (X0 < 0.0f && X1 > 0.0f)
        Flags |= PLW_Left;
    if (X1 > 1.0f && X0 < 1.0f)
        Flags |= PLW_Right;
    if (Y0 < 0.0f && Y1 > 0.0f)
        Flags |= PLW_Top;
    if (Y1 > 1.0f && Y0 < 1.0f)
        Flags |= PLW_Bottom;
    return GExtraProceduralLines[Flags];
}

// WrapProceduralLines: copies every line and adds the copies that stand on the other side of the edges it crosses and
// of the corners between them. The name is invented.
void WrapProceduralLines(TArray<FProceduralLineVertex> &Source, BYTE *Wraps,
                         TArray<FProceduralLineVertex> &Dest)
{
    INT Count = Source.Num() / 2;
    INT Index = 0;
    for (INT i = 0; i < Count; i++) {
        FProceduralLineVertex V0 = Source(i * 2);
        FProceduralLineVertex V1 = Source(i * 2 + 1);
        Dest(Index++).Set(V0.X, V0.Y, V0.unk_8, V0.unk_c);
        Dest(Index++).Set(V1.X, V1.Y, V1.unk_8, V1.unk_c);
        BYTE Flags = Wraps[i];
        if (Flags) {
            if (Flags & PLW_Left) {
                Dest(Index++).Set(V0.X + 1.0f, V0.Y, V0.unk_8, V0.unk_c);
                Dest(Index++).Set(V1.X + 1.0f, V1.Y, V1.unk_8, V1.unk_c);
            }
            if (Flags & PLW_Right) {
                Dest(Index++).Set(V0.X - 1.0f, V0.Y, V0.unk_8, V0.unk_c);
                Dest(Index++).Set(V1.X - 1.0f, V1.Y, V1.unk_8, V1.unk_c);
            }
            if (Flags & PLW_Top) {
                Dest(Index++).Set(V0.X, V0.Y + 1.0f, V0.unk_8, V0.unk_c);
                Dest(Index++).Set(V1.X, V1.Y + 1.0f, V1.unk_8, V1.unk_c);
            }
            if (Flags & PLW_Bottom) {
                Dest(Index++).Set(V0.X, V0.Y - 1.0f, V0.unk_8, V0.unk_c);
                Dest(Index++).Set(V1.X, V1.Y - 1.0f, V1.unk_8, V1.unk_c);
            }
            if ((Flags & (PLW_Left | PLW_Top)) == (PLW_Left | PLW_Top)) {
                Dest(Index++).Set(V0.X + 1.0f, V0.Y + 1.0f, V0.unk_8, V0.unk_c);
                Dest(Index++).Set(V1.X + 1.0f, V1.Y + 1.0f, V1.unk_8, V1.unk_c);
            }
            if ((Flags & (PLW_Left | PLW_Bottom)) == (PLW_Left | PLW_Bottom)) {
                Dest(Index++).Set(V0.X + 1.0f, V0.Y - 1.0f, V0.unk_8, V0.unk_c);
                Dest(Index++).Set(V1.X + 1.0f, V1.Y - 1.0f, V1.unk_8, V1.unk_c);
            }
            if ((Flags & (PLW_Right | PLW_Top)) == (PLW_Right | PLW_Top)) {
                Dest(Index++).Set(V0.X - 1.0f, V0.Y + 1.0f, V0.unk_8, V0.unk_c);
                Dest(Index++).Set(V1.X - 1.0f, V1.Y + 1.0f, V1.unk_8, V1.unk_c);
            }
            if ((Flags & (PLW_Right | PLW_Bottom)) == (PLW_Right | PLW_Bottom)) {
                Dest(Index++).Set(V0.X - 1.0f, V0.Y - 1.0f, V0.unk_8, V0.unk_c);
                Dest(Index++).Set(V1.X - 1.0f, V1.Y - 1.0f, V1.unk_8, V1.unk_c);
            }
        }
    }
}

// UProceduralTexture::DrawLines: draws lines into the texture, with the parts that go on at the other side when the
// texture repeats itself. The name is invented.
void UProceduralTexture::DrawLines(FRenderInterface *RI, TArray<FProceduralLineVertex> &Vertices, INT Option1,
                                   INT Option2, UBOOL bWrap)
{
    if (bActive && Vertices.Num()) {
        INT Count = Vertices.Num() / 2;
        static TArray<BYTE> Wraps;
        Wraps.ArrayNum = 0;
        Wraps.AddZeroed(Count);
        INT Extra = 0;
        if (bWrap) {
            for (INT i = 0; i < Count; i++) {
                FProceduralLineVertex V0 = Vertices(i * 2);
                FProceduralLineVertex V1 = Vertices(i * 2 + 1);
                BYTE &Flags = Wraps(i);
                Extra += GetLineWraps(Flags, V0.X, V0.Y, V1.X, V1.Y);
            }
        }
        Count += Extra;
        TArray<FProceduralLineVertex> Wrapped(Count * 2);
        WrapProceduralLines(Vertices, (BYTE *)Wraps.Data, Wrapped);
        ((FProceduralRenderInterface *)RI)->DrawProceduralLines(Wrapped, Count, Option1, Option2);
    }
}
