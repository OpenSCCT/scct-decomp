// versus_bsp_lit_node_link.cpp -- link context for versus_bsp_lit_node.cpp
#include "versus_bsp_lit_node_types.h"

// FBspNodeList::FBspNodeList, 0x135a10
__declspec(noinline) FBspNodeList::FBspNodeList(UModel *InModel, INT InSection)
{
    Model = InModel;
    iSection = InSection;
    NumNodes = 0;
    NumTriangles = 0;
    Nodes = New<INT>(GSceneMem, Model->Sections(iSection).NumNodes);
}

// FBspLightDrawList::FBspLightDrawList, 0x14e660
__declspec(noinline) FBspLightDrawList::FBspLightDrawList(const FBspNodeList &DrawList,
                                                          FDynamicLight *InLight)
    : FBspNodeList(DrawList.Model, DrawList.iSection), Light(InLight)
{
}
