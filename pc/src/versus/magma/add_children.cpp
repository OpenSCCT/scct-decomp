// add_children.cpp -- adds an element to a Magma area and an area to a menu file
//
// Class and method names are invented.

#include "heap.h"
#include "files.h"

// MgmArea::AddChild
void MgmArea::AddChild(MgmChild *Element)
{
    Children.push_back(Element);
}

// MgmPackage::AddArea
void MgmPackage::AddArea(MgmArea *Area)
{
    Areas.push_back(Area);
}
