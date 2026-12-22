// versus_mgm_area_lifetime.cpp -- constructors and destructors of the Magma areas
//
// The destructors of MgmPage and MgmStateArea are the ones the compiler writes.

#include "versus_mgm_heap.h"
#include "versus_mgm_objects.h"

class MgmElement : public MgmInterface {
};

// MgmArea::MgmArea
MgmArea::MgmArea()
    : Id(0), Time(0.0f), MillisecondsPerFrame(100), Playing(1), Visible(1)
{
}

// MgmArea::~MgmArea
MgmArea::~MgmArea()
{
    std::vector<MgmElement *, MagmaAllocator<MgmElement *> >::iterator It;
    for (It = Elements.begin(); It != Elements.end(); ++It)
        delete *It;
    Elements.clear();
}

// MgmPage::MgmPage
MgmPage::MgmPage()
    : Focused(0), Hovered(0), unk_48(0), Captured(0)
{
}

// MgmToggleArea::MgmToggleArea
MgmToggleArea::MgmToggleArea()
{
    StateFrames.push_back(50);
    StateFrames.push_back(60);
    StateFrames.push_back(70);
    StateFrames.push_back(80);
    StateFrames.push_back(90);
}

// MgmStateArea::MgmStateArea
MgmStateArea::MgmStateArea()
{
    StateFrames.push_back(0);
    StateFrames.push_back(10);
    StateFrames.push_back(20);
    StateFrames.push_back(30);
    StateFrames.push_back(40);
}
