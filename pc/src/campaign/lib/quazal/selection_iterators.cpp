// selection_iterators.cpp -- the iterators over all stations and over all duplicated objects

#include "log.h"
#include "promotion_referee_definition.h"
#include "root_do.h"
#include "selection_iterators.h"
#include "station_definition.h"

namespace Quazal {

// SelectionIteratorOf::SelectionIteratorOf -- goes to the first object of the class. The name is invented, a text in it
// names SelectionIteratorTemplate.h.
template SelectionIteratorOf<Station, StationClass>::SelectionIteratorOf(unsigned int kind);
template SelectionIteratorOf<DuplicatedObject, RootDOClass>::SelectionIteratorOf(unsigned int kind);
template SelectionIteratorOf<DuplicatedObject, RootDOClass>::SelectionIteratorOf();
template SelectionIteratorOf<PromotionRefereeData, PromotionRefereeClass>::SelectionIteratorOf(unsigned int kind);

// SelectionIteratorOf::ChooseClass -- leaves out the objects of other classes. The name is invented, a text in it names
// SelectionIteratorTemplate.h.
template void SelectionIteratorOf<DuplicatedObject, RootDOClass>::ChooseClass();
template void SelectionIteratorOf<PromotionRefereeData, PromotionRefereeClass>::ChooseClass();

// SelectionIterator::~SelectionIterator -- gives the filter back. The name is invented.
template SelectionIteratorOf<Station, StationClass>::~SelectionIteratorOf();
template SelectionIteratorOf<PromotionRefereeData, PromotionRefereeClass>::~SelectionIteratorOf();

} // namespace Quazal
