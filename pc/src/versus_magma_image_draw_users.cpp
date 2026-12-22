// versus_magma_image_draw_users.cpp -- a user of the image keyframe, linked in as context
//
// Compiled without /GL, so the link holds the keyframe's destructor to its ordinary convention, which
// the unwind code of FMagmaImageItem::Render (0x154600) shows. Never a unit.
struct MgmImage {
    virtual ~MgmImage();
};

void DestroyImage(MgmImage *Image)
{
    Image->MgmImage::~MgmImage();
}
