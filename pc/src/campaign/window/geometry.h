// geometry.h -- points and rectangles in pixels
#ifndef CAMPAIGN_WINDOW_GEOMETRY_H
#define CAMPAIGN_WINDOW_GEOMETRY_H

#include "../../unreal_types.h"
#include "window_api.h"

struct FPoint {
    INT X, Y;

    FPoint() {}
    FPoint(INT InX, INT InY) : X(InX), Y(InY) {}
    FPoint(const POINT &P) : X(P.x), Y(P.y) {}
    operator POINT *() const { return (POINT *)this; }
    INT &operator()(INT i) { return (&X)[i]; }
    FPoint operator+(const FPoint &P) const { return FPoint(*this) += P; }
    FPoint operator-(const FPoint &P) const { return FPoint(*this) -= P; }
    FPoint &operator+=(const FPoint &P) { X += P.X; Y += P.Y; return *this; }
    FPoint &operator-=(const FPoint &P) { X -= P.X; Y -= P.Y; return *this; }
};

struct FRect {
    FPoint Min, Max;

    FRect() {}
    FRect(INT X0, INT Y0, INT X1, INT Y1) : Min(X0, Y0), Max(X1, Y1) {}
    FRect(FPoint InMin, FPoint InMax) : Min(InMin), Max(InMax) {}
    FRect(RECT R) : Min(R.left, R.top), Max(R.right, R.bottom) {}
    operator RECT *() const { return (RECT *)this; }
    INT Width() const { return Max.X - Min.X; }
    INT Height() const { return Max.Y - Min.Y; }
    FPoint Size() const { return FPoint(Max.X - Min.X, Max.Y - Min.Y); }
    FRect operator+(const FRect &R) const { return FRect(Min + R.Min, Max + R.Max); }     // 0x16d60
    FRect operator+(const FPoint &P) const { return FRect(Min + P, Max + P); }
    FRect operator-(const FPoint &P) const { return FRect(Min - P, Max - P); }
    FRect Inner(FPoint P) const { return FRect(Min + P, Max - P); }
};

#endif
