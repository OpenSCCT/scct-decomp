// versus_viewport_destroy_users.cpp -- an ordinary caller of ~UViewport, as context
//
// Never a unit. Compiled without /GL. The destructor is virtual and keeps the ordinary member
// convention in retail, where the clean-up of the derived constructor passes it the object in ecx.
class UViewport {
public:
    virtual ~UViewport();
};

// Scaffolding for the link, not part of any unit.
void DestroyViewport(UViewport *Viewport)
{
    Viewport->UViewport::~UViewport();
}
