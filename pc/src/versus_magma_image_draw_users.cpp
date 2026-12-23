// versus_magma_image_draw_users.cpp -- a user of the image keyframe, linked in as context
//
// Compiled without /GL, so the link holds the keyframe's destructor to its ordinary convention, which
// the unwind code of FMagmaImageItem::Draw (0x154600) shows. Never a unit.
#include "versus_mgm_key_states.h"

void DestroyImage(MgmImageKeyframe *Image)
{
    Image->MgmImageKeyframe::~MgmImageKeyframe();
}
