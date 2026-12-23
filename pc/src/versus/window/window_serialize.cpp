// window_serialize.cpp -- what an archive keeps of a window
#include "property_items.h"

// WWindow::Serialize
void WWindow::Serialize(FArchive &Ar)
{
    Ar << PersistentName;
}
