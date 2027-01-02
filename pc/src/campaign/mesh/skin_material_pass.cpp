// skin_material_pass.cpp -- one section of a skin as its material draws it
#include "skeletal_views.h"
#include "../render/render_interface.h"

// VIEW: the class of mesh/skin_vertex_stream.cpp (vtable 0x110cf8b8), to be joined with that source. The name is invented.
struct FSkinPass : public FMaterialPass {
    FSkinPass(const void *InConstants, FSkinSection *InSection);                            // 0xd0220
    virtual void Draw(FRenderInterface *RI);                                                // 2, 0xd0260

    FSkinSection *Section;                  // 0x1c
    INT           Type;                     // 0x20
};

// FSkinPass::Draw
void FSkinPass::Draw(FRenderInterface *RI)
{
    RI->DrawIndexedPrimitive(Type, Section->unk_2, Section->unk_12, Section->unk_4, Section->unk_6);
}
