// magma_geometry.h -- the small types of the Magma menu library
//
// Class and member names of the library are invented unless a comment gives their source.
#ifndef VERSUS_MAGMA_MAGMA_GEOMETRY_H
#define VERSUS_MAGMA_MAGMA_GEOMETRY_H

#include "../build.h"
#include "../../unreal_types.h"

// The CRC32 of a lowercase name, or the number a file gives. Zero means none.
class MgmId {
public:
    MgmId() : Value(0) {}
    MgmId(DWORD InValue) : Value(InValue) {}
    ~MgmId() {}

    bool operator==(const MgmId &Other) const { return Value == Other.Value; }
    bool operator<(const MgmId &Other) const { return Value < Other.Value; }

    DWORD Value;
};

MgmId MgmNameId(const char *Name);

struct MgmPoint {
    MgmPoint() : X(0), Y(0) {}
    MgmPoint(short InX, short InY) : X(InX), Y(InY) {}

    short X, Y;
};

struct MgmImageRegion {
    MgmImageRegion() : Left(0), Right(0), Top(0), Bottom(0) {}
    MgmImageRegion(short InLeft, short InRight, short InTop, short InBottom)
        : Left(InLeft), Right(InRight), Top(InTop), Bottom(InBottom) {}

    // An empty region at a point.
    MgmImageRegion(const MgmPoint &Point)
        : Left(Point.X), Right(Point.X), Top(Point.Y), Bottom(Point.Y) {}

    INT GetWidth() const { return Right - Left; }
    INT GetHeight() const { return Bottom - Top; }
    void SetHeight(INT Height) { Bottom = Height + Top; }
    void SetPosition(const MgmPoint &Position);
    void MoveTo(INT X, INT Y);
    void Translate(INT DeltaX, INT DeltaY);
    void SetUnion(const MgmImageRegion &First, const MgmImageRegion &Second);
    bool Contains(const MgmPoint &Point) const
    {
        return Point.X >= Left && Point.X <= Right && Point.Y >= Top && Point.Y <= Bottom;
    }

    short Left, Right, Top, Bottom;
};

struct MgmMouseEvent {
    MgmMouseEvent(INT InButton, const MgmPoint &InPosition)
        : Button(InButton), Position(InPosition) {}

    INT Button;
    MgmPoint Position;
};

// A key, or a character with no key.
struct MgmKeyEvent {
    INT Key;
    TCHAR Character;
};

#endif
