// versus_magma_image_item.cpp -- how the image a Magma page shows is destroyed
//
// FMagmaImageItem is the invented name versus_magma_image_draw.h gives the class of the vtable at
// VA 0x10c03218; MgmDrawable is the library class it derives from (versus_mgm_drawable_bounds.cpp).
#include "versus_build.h"
#include "versus_malloc.h"

extern const TCHAR GMagmaAllocTag[];

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, GMagmaAllocTag); }
inline void __cdecl operator delete(void *Ptr) { GMalloc->Free(Ptr); }

class MgmKeyframe;
struct MgmImageRegion;

// The library's base of images, texts, sliders and lists.
class MgmDrawable {
public:
    MgmDrawable();
    virtual ~MgmDrawable();
    virtual void Accept(void *Visitor);
    virtual void Draw() = 0;
    virtual INT GetType() const = 0;
    virtual MgmImageRegion &GetBounds(MgmImageRegion &Bounds);

    MgmKeyframe *Keyframe;                      // 0x04
};

// The engine's image. It declares no destructor, so the compiler writes both of them.
class FMagmaImageItem : public MgmDrawable {
public:
    virtual void Draw();
    virtual INT GetType() const;
};

// Stands for the factory at 0x154140, which makes one: the constructor call there is what makes
// the compiler write the vtable and with it the deleting destructor.
MgmDrawable *CreateImageItem()
{
    return new FMagmaImageItem;
}
