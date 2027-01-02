// debug_display.cpp -- draws for the parts of the library that are being debugged
//
// The names of the functions are invented.
#include "debug_display.h"

// Forgets a viewer that is being closed.
void hkDebugDisplay::removeViewer(hkDebugDisplayViewer* viewer)
{
    int index = m_viewers.indexOf(viewer);
    if (index >= 0) {
        m_viewers.removeAt(index);
    }
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_04(int a, int b, int c, int d, int e)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_04(a, b, c, d, e);
    }
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_08(int a, int b, int c, int d)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_08(a, b, c, d);
    }
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_0c(int a, int b, int c, int d)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_0c(a, b, c, d);
    }
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_10(int a, int b, int c)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_10(a, b, c);
    }
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_14(int a, int b, int c, int d, int e, int f, int g)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_14(a, b, c, d, e, f, g);
    }
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_18(int a, int b, int c)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_18(a, b, c);
    }
}

// Draws a line.
void hkDebugDisplay::displayLine(const hkVector4& start, const hkVector4& end, int color,
    int viewerId)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->displayLine(start, end, color, viewerId);
    }
}

// Draws three lines that cross at a place.
void hkDebugDisplay::displayStar(const hkVector4& center, hkReal halfLength, int color,
    int viewerId)
{
    for (int i = 0; i < 3; i++) {
        hkVector4 way;
        way.setZero();
        way(i) = halfLength;
        hkVector4 start;
        start.setAdd(way, center);
        hkVector4 end;
        end.setSub(center, way);
        displayLine(start, end, color, viewerId);
    }
}

// Draws a square on a plane with the normal of the plane.
void hkDebugDisplay::displayPlane(const hkVector4& plane, const hkVector4& offset,
    hkReal halfLength, int color,
                                  int viewerId)
{
    hkVector4 center = offset;
    center.addMul(plane(3), plane);

    hkVector4 side;
    int axis = (plane.getLargestAxis() + 1) % 3;
    side.setZero();
    side(axis) = 1.0f;
    side.setCross(plane, side);
    side.normalize3();
    side.setMul(halfLength);
    hkVector4 otherSide;
    otherSide.setCross(side, plane);
    hkReal scale = otherSide.inverseLength3();
    otherSide.setMul(scale);
    otherSide.setMul(halfLength);

    for (int i = 0; i < 4; i++) {
        hkVector4 start;
        if (i % 4 / 2) {
            start.setSub(center, otherSide);
        } else {
            start.setAdd(center, otherSide);
        }
        if ((i + 1) % 4 / 2) {
            start.sub(side);
        } else {
            start.add(side);
        }
        hkVector4 end;
        if ((i + 1) % 4 / 2) {
            end.setSub(center, otherSide);
        } else {
            end.setAdd(center, otherSide);
        }
        if ((i + 2) % 4 / 2) {
            end.sub(side);
        } else {
            end.add(side);
        }
        displayLine(start, end, color, viewerId);
    }
    displayArrow(center, plane, color, viewerId);
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_20(int a, int b, int c)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_20(a, b, c);
    }
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_28(int a, int b, int c, int d)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_28(a, b, c, d);
    }
}

// Hands the call on to all viewers.
void hkDebugDisplay::unk_24(int a, int b, int c)
{
    for (int i = 0; i < m_viewers.getSize(); i++) {
        m_viewers[i]->getHandler()->unk_24(a, b, c);
    }
}

// Takes a viewer that has been opened.
void hkDebugDisplay::addViewer(hkDebugDisplayViewer* viewer)
{
    m_viewers.pushBack(viewer);
}

// Makes the display at the start of the library.
hkCountedObject* hkDebugDisplay::create()
{
    return new hkDebugDisplay;
}
