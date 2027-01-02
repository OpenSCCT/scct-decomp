// container_members.cpp -- small members of the library's containers that the program keeps a copy of
#include "keyframes.h"
#include "slider_content.h"
#include <vector>

// std::vector<Scrollable *>::operator[] gives the place of one element. The standard library's name.
template magma::Scrollable *&
std::vector<magma::Scrollable *, magma::Allocator<magma::Scrollable *> >::operator[](size_type);

namespace magma {

// Allocator<T>::Allocator for the blocks of the position keyframes. It has nothing to set.
template Allocator<BlockPool<PositionKeyframe>::Block>::Allocator();

// Allocator<T>::Allocator for the blocks of the position keyframes, from another allocator.
template Allocator<BlockPool<PositionKeyframe>::Block>::Allocator(
    const Allocator<BlockPool<PositionKeyframe>::Block> &);

} // namespace magma
