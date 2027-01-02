// unchecked_compare.h -- the comparison of the library's string class
//
// FAKEMATCH: the library has its own copy of the string class (see allocator.h), and that copy
// does not test the offset. This specialization takes the test out of the standard class.
// To be joined with allocator.h.
#ifndef CAMPAIGN_MAGMA_UNCHECKED_COMPARE_H
#define CAMPAIGN_MAGMA_UNCHECKED_COMPARE_H

#include "allocator.h"

namespace std {

template <>
inline int magma::String::compare(unsigned int _Off, unsigned int _N0, const char *_Ptr,
                                  unsigned int _Count) const
{
    if (_Mysize - _Off < _N0)
        _N0 = _Mysize - _Off;
    size_type _Ans = _N0 == 0 ? 0 : char_traits<char>::compare(_Myptr() + _Off, _Ptr,
                                                               _N0 < _Count ? _N0 : _Count);
    return _Ans != 0 ? (int)_Ans : _N0 < _Count ? -1 : _N0 == _Count ? 0 : +1;
}

} // namespace std

#endif // CAMPAIGN_MAGMA_UNCHECKED_COMPARE_H
