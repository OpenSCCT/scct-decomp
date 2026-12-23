// light_beam_set.cpp -- the light beam's setup starts as every vertex shader setup does
class FD3DRenderInterface;

// The names are those of d3d/setup_classes.h and d3d/light_beam_setup.h.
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
