// triangle_record.cpp -- makes a triangle from a construction record
#include "../cinfo_functions.h"
#include "solid_shapes.h"

// Takes everything from the record.
__forceinline hkTriangleShape::hkTriangleShape(const Cinfo& cinfo) : hkConvexShape(cinfo)
{
    m_vertexA = cinfo.m_vertexA;
    m_vertexB = cinfo.m_vertexB;
    m_vertexC = cinfo.m_vertexC;
}

// The function that makes a triangle from a record. Keeping its address makes the compiler give it out. This function
// is not part of the image.
void* (*hkKeepTriangleCreation())(const void*)
{
    return &hkCinfoFunctionsOf<hkTriangleShape>::createFunc;
}

#pragma inline_depth(0)
// Makes the compiler give out the constructor. This function is not part of the image.
hkTriangleShape* hkKeepTriangleStart(const hkTriangleShape::Cinfo& cinfo)
{
    return new hkTriangleShape(cinfo);
}
#pragma inline_depth()
