// versus_stlport_vector_members.h -- the body of vector's destructor
//
// It stands apart from the class because the ubi.com library's files differ in whether they see
// it. The lobby client calls the destructor at 0x2bff70 and keeps the exception states around
// it; with the body in sight the compiler leaves those states out.

#ifndef VERSUS_STLPORT_VECTOR_MEMBERS_H
#define VERSUS_STLPORT_VECTOR_MEMBERS_H

#include "versus_stlport_vector.h"

namespace _STL {
    template <class T, class A>
    inline vector<T, A>::~vector()
    {
        _Destroy( _M_start, _M_finish );
    }
}

#endif
