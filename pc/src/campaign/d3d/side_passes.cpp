// side_passes.cpp -- surfaces that show both sides and light each of them in its own way
#include "d3d_render_device.h"

// VIEW: part of FD3DRenderInterface, to be joined with d3d/d3d_render_interface.h. The names are invented.
class FD3DSideDrawer : public FD3DRenderInterface {
public:
    void DrawSides(FMaterialPass *Pass, FLOAT Back, FLOAT Offset);
    __forceinline void SetSideConstant(FLOAT Side, FLOAT Back, FLOAT Offset);
};

// FD3DRenderInterface::SetSideConstant: the constant that tells the vertex shader which side of a surface it sees.
__forceinline void FD3DSideDrawer::SetSideConstant(FLOAT Side, FLOAT Back, FLOAT Offset)
{
    FLOAT Values[4] = { Side, Back, Offset, 0.f };
    RenDev->SetVertexShaderConstants(5, Values, 1);
}

// FD3DRenderInterface::DrawSides: draws a pass and tells the vertex shader which side of a surface it sees. Where both
// sides show and the back differs it draws one after the other. The name is invented.
void FD3DSideDrawer::DrawSides(FMaterialPass *Pass, FLOAT Back, FLOAT Offset)
{
    if (Pass->unk_10 == 0 && Back != -1.f) {
        SetSideConstant(-unk_4a4, Back, Offset);
        RenDev->SetCullMode(D3DCULL_CCW, D3DCULL_CW);
        Pass->Draw(this);
        SetSideConstant(unk_4a4, Back, Offset);
        RenDev->SetCullMode(D3DCULL_CW, D3DCULL_CCW);
        Pass->Draw(this);
        RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
        unk_4a8 = unk_4a4;
        unk_4ac = Back;
        return;
    }
    FLOAT Side = Pass->unk_10 == 2 ? -unk_4a4 : unk_4a4;
    if (unk_4a8 != Side || (Back != 0.f && unk_4ac != Back)) {
        SetSideConstant(Side, Back, Offset);
        unk_4a8 = Side;
        unk_4ac = Back;
    }
    Pass->Draw(this);
}
