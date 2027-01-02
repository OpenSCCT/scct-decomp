// mopp_queries.cpp -- how a machine starts on the program of a tree of boxes
//
// The names are invented. The functions that start with a box stand in the image twice: on their own and inside the
// queries.
#include "../../../math/app_round.h"
#include "mopp_box_start.h"

// Takes a shape that was found.
void hkMoppSphereMachine::addKey(hkShapeKey key, int property)
{
    m_keys->pushBack(key);
}

// Runs the program for a box along the axes.
void hkMoppBoxMachine::query(const hkMoppCode* code, const hkAabb& box, hkArray<hkShapeKey>& keys)
{
    m_keys = &keys;
    m_code = code;
    __declspec(align(16)) hkMoppBoxQuery query;
    start(box.m_min, box.m_max, query);
    run(&query, code->getProgram());
}

#pragma inline_depth(0)
// Makes the compiler give out the two starts as functions of their own. This function is not part of the image.
void hkKeepMoppStarts(hkMoppBoxMachine& machine, const hkTransform& transform, const hkVector4& v, hkMoppBoxQuery& query)
{
    machine.start(v, v, query);
    machine.start(v, transform, 0.0f, query);
}
#pragma inline_depth()
