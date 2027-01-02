// sweep_and_prune_nodes.cpp -- the small functions of the ends and nodes of hkSweepAndPrune
//
// Retail keeps a copy of each of these inline functions. The tables below ask the compiler for them.
// The names in this file are invented.
#include "sweep_and_prune.h"

typedef hkSweepAndPrune::EndPoint EndPoint;
typedef hkSweepAndPrune::Marker Marker;
typedef hkSweepAndPrune::Node Node;

// Where the ends of a box stand.
extern unsigned short& (Node::*const hkGetPosition[2])(int) = {&Node::getMin, &Node::getMax};
extern void (Node::*const hkSetPosition)(int, int, unsigned short) = &Node::setPosition;
extern unsigned int (Node::*const hkIsApart[3])(const Node&) const = {
    &Node::isApartYz, &Node::isApartXy, &Node::isApartXz
};

// Nodes that stand for a marker.
extern unsigned int (Node::*const hkIsMarker)() const = &Node::isMarker;
extern Marker& (Node::*const hkGetMarker)(Marker*) const = &Node::getMarker;

// The order of the ends on an axis.
extern int (EndPoint::*const hkIsMaxEnd)() const = &EndPoint::isMax;
extern hkBool (EndPoint::*const hkIsEndBefore)(const EndPoint&) const = &EndPoint::operator<;
template void hkQuickSort<EndPoint, hkLess<EndPoint> >(EndPoint*, int, int, hkLess<EndPoint>);
