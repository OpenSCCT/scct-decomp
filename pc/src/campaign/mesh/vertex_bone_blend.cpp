// vertex_bone_blend.cpp -- how the bones together move one vertex of a skin
#include "skeletal_views.h"

// VIEW: part of FCoords, to be joined with math/core_math.h (the same struct stands in coords_operators.cpp)
struct FBlendedCoords : public FCoords {
    FBlendedCoords() {}
    FBlendedCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : FCoords(InOrigin, InX, InY, InZ)
    {
    }

    FBlendedCoords operator*(FLOAT Scale) const;                                            // 0xc8a00
    FBlendedCoords &operator+=(const FBlendedCoords &Other);                                // 0xc8ac0
};

// A vertex of a skin, 0x24 bytes: four places in the palette of its section and their weights, a byte each. The name is
// invented.
struct FSkinnedVertex {
    BYTE  unk_0[0x1c];
    union {
        DWORD Bones;                        // 0x1c
        BYTE  BoneBytes[4];
    };
    union {
        DWORD Weights;                      // 0x20
        BYTE  WeightBytes[4];
    };
};

// FindPaletteBone: the bone with a place in the palette, 0 when none has it. The name is invented. The copy on its own
// stands in bone_palette_queries.cpp.
__forceinline INT FindPaletteBone(TMap<BYTE, BYTE> &Palette, const INT &Place)
{
    for (INT i = 0; i < Palette.Pairs.Num(); i++) {
        TMapBase<BYTE, BYTE>::TPair *Pairs = &Palette.Pairs(0);
        if (Place == Pairs[i].Value)
            return Pairs[i].Key;
    }
    return 0;
}

// BlendVertexBones: the sum of what the bones do to a vertex, each by its weight. The name is invented.
FCoords BlendVertexBones(const FSkinnedVertex &Vertex, TArray<FBlendedCoords> &Bones, TMap<BYTE, BYTE> &Palette)
{
    FBlendedCoords Result(GDefaultVector, GDefaultVector, GDefaultVector, GDefaultVector);
    if (Vertex.Weights & 0xff)
        Result += Bones(FindPaletteBone(Palette, Vertex.Bones & 0xff)) * ((Vertex.Weights & 0xff) * (1.f / 255.f));
    if (Vertex.Weights & 0xff00)
        Result += Bones(FindPaletteBone(Palette, Vertex.BoneBytes[1])) * (Vertex.WeightBytes[1] * (1.f / 255.f));
    if (Vertex.Weights & 0xff0000)
        Result += Bones(FindPaletteBone(Palette, Vertex.BoneBytes[2])) * (Vertex.WeightBytes[2] * (1.f / 255.f));
    if (Vertex.Weights & 0xff000000)
        Result += Bones(FindPaletteBone(Palette, Vertex.BoneBytes[3])) * (Vertex.WeightBytes[3] * (1.f / 255.f));
    return Result;
}
