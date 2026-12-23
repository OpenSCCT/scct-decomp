// image_draw_users.cpp -- a user of the image keyframe, linked in as context
#include "../key_states.h"

// DestroyImage
void DestroyImage(MgmImageKeyframe *Image)
{
    Image->MgmImageKeyframe::~MgmImageKeyframe();
}
