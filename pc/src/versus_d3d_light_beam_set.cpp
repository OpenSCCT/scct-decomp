// versus_d3d_light_beam_set.cpp -- the light beam's setup starts as every vertex shader setup does
class FD3DRenderInterface;

// The names are those of versus_d3d_setup_classes.h and versus_d3d_light_beam_setup.h.
class FD3DVertexShaderSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
};

class FD3DLightBeamSetup : public FD3DVertexShaderSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
};

// FD3DLightBeamSetup::Set
void FD3DLightBeamSetup::Set(FD3DRenderInterface *RI)
{
    FD3DVertexShaderSetup::Set(RI);
}
