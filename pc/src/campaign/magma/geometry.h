// geometry.h -- the small types of the Magma menu library
//
// The program exports magma::PixmapFontUnreal::Load( const char *, const char *, magma::Package *
// ), so the library lives in the namespace magma, names its classes plainly and takes the built-in
// types. Names of contents, actions and attributes come from the library's own name tables and from
// the attributes of its files. Every other class and member name in this folder is invented.
#ifndef CAMPAIGN_MAGMA_GEOMETRY_H
#define CAMPAIGN_MAGMA_GEOMETRY_H

namespace magma {

// The checksum of a name, or the number a file gives. Zero means none.
class Id {
public:
    Id() : value(0) {}
    Id(unsigned int inValue) : value(inValue) {}
    ~Id() {}

    bool operator==(const Id &other) const { return value == other.value; }
    bool operator<(const Id &other) const { return value < other.value; }

    unsigned int value;
};

// The checksum that stands for a name.
Id HashName(const char *name);

struct Point {
    Point() : x(0), y(0) {}
    Point(short inX, short inY) : x(inX), y(inY) {}

    short x, y;
};

struct Region {
    Region() : left(0), right(0), top(0), bottom(0) {}
    Region(short inLeft, short inRight, short inTop, short inBottom)
        : left(inLeft), right(inRight), top(inTop), bottom(inBottom) {}
    Region(const Point &first, const Point &second)
        : left(first.x), right(second.x), top(first.y), bottom(second.y) {}

    void Assign(const Region &other)
    {
        left = other.left;
        right = other.right;
        top = other.top;
        bottom = other.bottom;
    }
    void SetUnion(const Region &first, const Region &second)
    {
        left = first.left < second.left ? first.left : second.left;
        right = first.right > second.right ? first.right : second.right;
        top = first.top < second.top ? first.top : second.top;
        bottom = first.bottom > second.bottom ? first.bottom : second.bottom;
    }
    bool Contains(const Point &point) const
    {
        return point.x >= left && point.x <= right && point.y >= top && point.y <= bottom;
    }

    int GetWidth() const { return right - left; }
    int GetHeight() const { return bottom - top; }
    void GetPosition(Point &position) const
    {
        position.x = left;
        position.y = top;
    }
    void SetHeight(short height) { bottom = top + height; }
    void SetPosition(const Point &position);
    void MoveTo(int x, int y);
    void Translate(int deltaX, int deltaY)
    {
        left += deltaX;
        right += deltaX;
        top += deltaY;
        bottom += deltaY;
    }
    void Normalize();

    short left, right, top, bottom;
};

// Four parts of a byte each, the lowest one blue.
struct Color {
    Color() : packed(0xffffffff) {}
    Color(unsigned int inPacked) : packed(inPacked) {}
    Color(unsigned char inBlue, unsigned char inGreen, unsigned char inRed, unsigned char inAlpha)
        : blue(inBlue), green(inGreen), red(inRed), alpha(inAlpha) {}

    union {
        unsigned int packed;
        struct {
            unsigned char blue, green, red, alpha;
        };
    };
};

struct Blend;

Color MixColor(Color from, Color to, const Blend &blend);

} // namespace magma

#endif // CAMPAIGN_MAGMA_GEOMETRY_H
