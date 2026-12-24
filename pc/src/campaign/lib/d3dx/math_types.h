// math_types.h -- vectors, matrix, quaternion, plane and colour of the D3DX 9 math library
#ifndef CAMPAIGN_LIB_D3DX_MATH_TYPES_H
#define CAMPAIGN_LIB_D3DX_MATH_TYPES_H

#include "../../../unreal_types.h"
#include "../../core/windows_types.h"

struct D3DXVECTOR2 {
    FLOAT x;
    FLOAT y;

    D3DXVECTOR2() {}
    __forceinline D3DXVECTOR2(FLOAT x, FLOAT y) : x(x), y(y) {}

    __forceinline D3DXVECTOR2 operator/(FLOAT divisor) const
    {
        FLOAT scale = 1.0f / divisor;
        return D3DXVECTOR2(x * scale, y * scale);
    }
};

struct D3DXVECTOR3 {
    FLOAT x;
    FLOAT y;
    FLOAT z;

    D3DXVECTOR3() {}
    __forceinline D3DXVECTOR3(FLOAT x, FLOAT y, FLOAT z) : x(x), y(y), z(z) {}

    __forceinline D3DXVECTOR3 &operator+=(const D3DXVECTOR3 &v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    __forceinline D3DXVECTOR3 &operator-=(const D3DXVECTOR3 &v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    __forceinline D3DXVECTOR3 &operator*=(FLOAT scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    __forceinline D3DXVECTOR3 &operator/=(FLOAT divisor)
    {
        FLOAT scale = 1.0f / divisor;
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
    __forceinline D3DXVECTOR3 operator+(const D3DXVECTOR3 &v) const
    {
        return D3DXVECTOR3(x + v.x, y + v.y, z + v.z);
    }
    __forceinline D3DXVECTOR3 operator-(const D3DXVECTOR3 &v) const
    {
        return D3DXVECTOR3(x - v.x, y - v.y, z - v.z);
    }
    __forceinline D3DXVECTOR3 operator*(FLOAT scale) const
    {
        return D3DXVECTOR3(x * scale, y * scale, z * scale);
    }
    __forceinline D3DXVECTOR3 operator/(FLOAT divisor) const
    {
        FLOAT scale = 1.0f / divisor;
        return D3DXVECTOR3(x * scale, y * scale, z * scale);
    }
};

struct D3DXVECTOR4 {
    FLOAT x;
    FLOAT y;
    FLOAT z;
    FLOAT w;

    D3DXVECTOR4() {}
    __forceinline D3DXVECTOR4(FLOAT x, FLOAT y, FLOAT z, FLOAT w) : x(x), y(y), z(z), w(w) {}

    __forceinline D3DXVECTOR4 operator/(FLOAT divisor) const
    {
        FLOAT scale = 1.0f / divisor;
        return D3DXVECTOR4(x * scale, y * scale, z * scale, w * scale);
    }
};

struct D3DXMATRIX {
    FLOAT m[4][4];
};

// D3DXMATRIXA16: a matrix on a 16-byte boundary, for the processor-specific routines.
struct __declspec(align(16)) D3DXMATRIXA16 : public D3DXMATRIX {};

struct D3DXQUATERNION {
    FLOAT x;
    FLOAT y;
    FLOAT z;
    FLOAT w;

    D3DXQUATERNION() {}
    __forceinline D3DXQUATERNION(FLOAT x, FLOAT y, FLOAT z, FLOAT w) : x(x), y(y), z(z), w(w) {}

    operator FLOAT *() { return &x; }

    __forceinline D3DXQUATERNION &operator/=(FLOAT divisor)
    {
        FLOAT scale = 1.0f / divisor;
        x *= scale;
        y *= scale;
        z *= scale;
        w *= scale;
        return *this;
    }
    __forceinline D3DXQUATERNION operator-() const
    {
        return D3DXQUATERNION(-x, -y, -z, -w);
    }
    __forceinline D3DXQUATERNION operator+(const D3DXQUATERNION &q) const
    {
        return D3DXQUATERNION(x + q.x, y + q.y, z + q.z, w + q.w);
    }
    __forceinline D3DXQUATERNION operator-(const D3DXQUATERNION &q) const
    {
        return D3DXQUATERNION(x - q.x, y - q.y, z - q.z, w - q.w);
    }
    __forceinline D3DXQUATERNION operator*(const D3DXQUATERNION &q) const;
    __forceinline D3DXQUATERNION operator*(FLOAT scale) const
    {
        return D3DXQUATERNION(x * scale, y * scale, z * scale, w * scale);
    }
    __forceinline D3DXQUATERNION operator/(FLOAT divisor) const
    {
        FLOAT scale = 1.0f / divisor;
        return D3DXQUATERNION(x * scale, y * scale, z * scale, w * scale);
    }
};

struct D3DXPLANE {
    FLOAT a;
    FLOAT b;
    FLOAT c;
    FLOAT d;

    D3DXPLANE() {}
    __forceinline D3DXPLANE(FLOAT a, FLOAT b, FLOAT c, FLOAT d) : a(a), b(b), c(c), d(d) {}

    operator const FLOAT *() const { return &a; }

    __forceinline D3DXPLANE operator-() const
    {
        return D3DXPLANE(-a, -b, -c, -d);
    }
};

struct D3DXCOLOR {
    FLOAT r;
    FLOAT g;
    FLOAT b;
    FLOAT a;

    D3DXCOLOR() {}
    __forceinline D3DXCOLOR(FLOAT r, FLOAT g, FLOAT b, FLOAT a) : r(r), g(g), b(b), a(a) {}
    __forceinline D3DXCOLOR(DWORD argb)
    {
        r = (FLOAT)(BYTE)(argb >> 16) * (1.0f / 255.0f);
        g = (FLOAT)(BYTE)(argb >> 8) * (1.0f / 255.0f);
        b = (FLOAT)(BYTE)argb * (1.0f / 255.0f);
        a = (FLOAT)(BYTE)(argb >> 24) * (1.0f / 255.0f);
    }

    __forceinline D3DXCOLOR operator-(const D3DXCOLOR &color) const
    {
        return D3DXCOLOR(r - color.r, g - color.g, b - color.b, a - color.a);
    }
    __forceinline D3DXCOLOR operator+(const D3DXCOLOR &color) const
    {
        return D3DXCOLOR(r + color.r, g + color.g, b + color.b, a + color.a);
    }
    __forceinline D3DXCOLOR operator*(FLOAT scale) const
    {
        return D3DXCOLOR(r * scale, g * scale, b * scale, a * scale);
    }
    __forceinline BOOL operator==(const D3DXCOLOR &color) const
    {
        return r == color.r && g == color.g && b == color.b && a == color.a;
    }
};

// D3DXFLOAT16: a number with 5 bits of exponent and 10 bits of fraction.
struct D3DXFLOAT16 {
    _WORD value;
};

#endif
