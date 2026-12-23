// versus_magma_image_item.cpp -- how the image a Magma page shows is destroyed
#include "versus_magma_image.h"
#include "versus_magma_text.h"

// Stands for the factory of contents: the constructor call makes the compiler write the vtable and
// with it the deleting destructor.
MgmContent *CreateImageItem()
{
    return new FMagmaImageItem;
}
