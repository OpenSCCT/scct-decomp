// versus_mgm_add_children.cpp -- adds an element to a Magma area and an area to a menu file
//
// Class and method names are invented.

#include "versus_mgm_heap.h"
#include "versus_mgm_file_reader.h"

// A loaded menu file. The rest of it is in versus_mgm_package.h.
class MgmPackage {
public:
    virtual ~MgmPackage();

    void AddArea(MgmArea *Area);

    std::vector<MgmArea *, MagmaAllocator<MgmArea *> > Areas;
};

// MgmArea::AddElement
void MgmArea::AddElement(MgmElement *Element)
{
    Elements.push_back(Element);
}

// MgmPackage::AddArea
void MgmPackage::AddArea(MgmArea *Area)
{
    Areas.push_back(Area);
}
