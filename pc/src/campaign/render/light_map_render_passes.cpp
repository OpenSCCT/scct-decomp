// light_map_render_passes.cpp -- the render interface through which the shadows of a light map are drawn: the values of
// a pass and what the device alone can do. The names of the functions are those of FRenderInterface.
#include "light_map_render_interface.h"

// FLightMapRenderInterface::VirtualSlot50: leaves something out of the pass and passes the call on
void FLightMapRenderInterface::VirtualSlot50(INT Value1, INT Value2)
{
    ((FMaterialPass *)Value1)->unk_10 = 0;
    RI->VirtualSlot50(Value1, Value2);
}

// FLightMapRenderInterface::SetVertexShaderMatrices: passes the call on
void FLightMapRenderInterface::SetVertexShaderMatrices(const FLOAT *Values, INT Count)
{
    RI->SetVertexShaderMatrices(Values, Count);
}

// FLightMapRenderInterface::SetPassIndex: takes the value over and passes it on
void FLightMapRenderInterface::SetPassIndex(INT Index)
{
    PassIndex = Index;
    RI->SetPassIndex(Index);
}

// FLightMapRenderInterface::VirtualSlot59: takes the value over and passes it on
void FLightMapRenderInterface::VirtualSlot59(const FMatrix &Matrix)
{
    unk_58 = Matrix;
    RI->VirtualSlot59(Matrix);
}

// FLightMapRenderInterface::VirtualSlot60: takes the value over and passes it on
void FLightMapRenderInterface::VirtualSlot60(const FMatrix &Matrix)
{
    unk_d8 = Matrix;
    RI->VirtualSlot60(Matrix);
}

// FLightMapRenderInterface::VirtualSlot61: takes the value over and passes it on
void FLightMapRenderInterface::VirtualSlot61(const FMatrix &Matrix)
{
    unk_98 = Matrix;
    RI->VirtualSlot61(Matrix);
}

// FLightMapRenderInterface::SetShadowLight: takes the value over and passes it on
void FLightMapRenderInterface::SetShadowLight(FDynamicLight *Light)
{
    ShadowLight = Light;
    RI->SetShadowLight(Light);
}

// FLightMapRenderInterface::VirtualSlot63: passes the call on
void FLightMapRenderInterface::VirtualSlot63() { RI->VirtualSlot63(); }

// FLightMapRenderInterface::VirtualSlot64: takes the value over and passes it on
void FLightMapRenderInterface::VirtualSlot64(const FFourNumbers &Value)
{
    unk_11c = Value;
    RI->VirtualSlot64(Value);
}

// FLightMapRenderInterface::VirtualSlot66: passes the call on
void FLightMapRenderInterface::VirtualSlot66(INT Value) { RI->VirtualSlot66(Value); }

// FLightMapRenderInterface::VirtualSlot67: passes the call on
void FLightMapRenderInterface::VirtualSlot67() { RI->VirtualSlot67(); }

// FLightMapRenderInterface::SetPassKind: takes the value over and passes it on
void FLightMapRenderInterface::SetPassKind(INT Kind)
{
    PassKind = Kind;
    RI->SetPassKind(Kind);
}

// FLightMapRenderInterface::SetPointSize: passes the call on
void FLightMapRenderInterface::SetPointSize(FLOAT Size) { RI->SetPointSize(Size); }

// FLightMapRenderInterface::VirtualSlot70: passes the call on
void FLightMapRenderInterface::VirtualSlot70(INT Value) { RI->VirtualSlot70(Value); }

// FLightMapRenderInterface::VirtualSlot71: passes the call on
INT FLightMapRenderInterface::VirtualSlot71() { return RI->VirtualSlot71(); }

// FLightMapRenderInterface::GetSharedTexture: passes the call on
UTexture *FLightMapRenderInterface::GetSharedTexture(INT Index)
{
    return ((FDeviceRenderInterface *)RI)->GetSharedTexture(Index);
}

// FLightMapRenderInterface::VirtualSlot88: passes the call on
void FLightMapRenderInterface::VirtualSlot88() { ((FDeviceRenderInterface *)RI)->VirtualSlot88(); }

// FLightMapRenderInterface::VirtualSlot89: passes the call on
void FLightMapRenderInterface::VirtualSlot89() { ((FDeviceRenderInterface *)RI)->VirtualSlot89(); }

// FLightMapRenderInterface::VirtualSlot90: passes the call on
void FLightMapRenderInterface::VirtualSlot90() { ((FDeviceRenderInterface *)RI)->VirtualSlot90(); }

// FLightMapRenderInterface::VirtualSlot91: passes the call on
void FLightMapRenderInterface::VirtualSlot91() { ((FDeviceRenderInterface *)RI)->VirtualSlot91(); }

// FLightMapRenderInterface::VirtualSlot92: passes the call on
void FLightMapRenderInterface::VirtualSlot92(INT Value1, INT Value2)
{
    ((FDeviceRenderInterface *)RI)->VirtualSlot92(Value1, Value2);
}

// FLightMapRenderInterface::VirtualSlot93: passes the call on
void FLightMapRenderInterface::VirtualSlot93(INT Value1, INT Value2)
{
    ((FDeviceRenderInterface *)RI)->VirtualSlot93(Value1, Value2);
}

// FLightMapRenderInterface::VirtualSlot94: passes the call on
void FLightMapRenderInterface::VirtualSlot94(INT Value1, INT Value2, INT Value3)
{
    ((FDeviceRenderInterface *)RI)->VirtualSlot94(Value1, Value2, Value3);
}

// FLightMapRenderInterface::VirtualSlot99: passes the call on
bool FLightMapRenderInterface::VirtualSlot99()
{
    return ((FDeviceRenderInterface *)RI)->VirtualSlot99();
}

// FLightMapRenderInterface::VirtualSlot104: passes the call on
void FLightMapRenderInterface::VirtualSlot104(UBitmapMaterial *Texture)
{
    ((FDeviceRenderInterface *)RI)->VirtualSlot104(Texture);
}

// FLightMapRenderInterface::VirtualSlot118: passes the call on
INT FLightMapRenderInterface::VirtualSlot118()
{
    return ((FDeviceRenderInterface *)RI)->VirtualSlot118();
}

// FLightMapRenderInterface::VirtualSlot119: passes the call on
INT FLightMapRenderInterface::VirtualSlot119()
{
    return ((FDeviceRenderInterface *)RI)->VirtualSlot119();
}
