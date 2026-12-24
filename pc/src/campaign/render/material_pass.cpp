// material_pass.cpp -- FMaterialPass, one draw call as a material sees it
#include "render_interface.h"

// FMaterialPass::FMaterialPass: a draw call of one kind. The name is invented.
FMaterialPass::FMaterialPass(INT InKind, const void *InConstants, bool Option1, bool Option2)
    : Kind(InKind), Constants(InConstants), unk_c(Option1), unk_d(Option2), unk_10(1), unk_14(0), State(0)
{
}
