// viewport_destroy_users.cpp -- an ordinary caller of ~UViewport, as context
//
// Never a unit.
class UViewport {
public:
    virtual ~UViewport();
};

// Scaffolding for the link, not part of the units.
void DestroyViewport(UViewport *Viewport)
{
    Viewport->UViewport::~UViewport();
}
