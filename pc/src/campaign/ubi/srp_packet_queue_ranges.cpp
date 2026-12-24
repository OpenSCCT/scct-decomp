// srp_packet_queue_ranges.cpp -- iterator arithmetic and range helpers of the queue of
// received packets of the ubi.com reliable protocol

#include "../lib/stlport/stlport_deque.h"

class clSegment;

template struct _STL::deque_iterator<clSegment*>;
template void _STL::_Destroy( _STL::deque_iterator<clSegment*>, _STL::deque_iterator<clSegment*> );
template _STL::deque_iterator<clSegment*> _STL::copy( _STL::deque_iterator<clSegment*>,
    _STL::deque_iterator<clSegment*>, _STL::deque_iterator<clSegment*> );
