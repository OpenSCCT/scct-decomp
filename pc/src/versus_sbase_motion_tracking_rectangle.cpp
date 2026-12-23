// versus_sbase_motion_tracking_rectangle.cpp -- the rectangles the motion tracking vision draws
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_sbase_mission_types.h"

// A rectangle on the screen. The names are invented.
struct FMotionRectangle {
    FLOAT MinX, MaxX;
    FLOAT MinY, MaxY;

    FMotionRectangle(FLOAT X1, FLOAT X2, FLOAT Y1, FLOAT Y2)
    {
        if (X1 > X2) {
            MinX = X2;
            MaxX = X1;
        } else {
            MinX = X1;
            MaxX = X2;
        }
        if (Y1 > Y2) {
            MinY = Y2;
            MaxY = Y1;
        } else {
            MinY = Y1;
            MaxY = Y2;
        }
    }
};

// The rectangles of a viewport. The names are invented.
class FMotionRectangles : public TArray<FMotionRectangle> {
public:
    void AddRectangle(FLOAT X1, FLOAT X2, FLOAT Y1, FLOAT Y2);
};

// FMotionRectangles::AddRectangle: adds the rectangle between two corners given in any order.
__declspec(noinline) void FMotionRectangles::AddRectangle(FLOAT X1, FLOAT X2, FLOAT Y1, FLOAT Y2)
{
    AddItem(FMotionRectangle(X1, X2, Y1, Y2));
}

// Scaffolding for the link, not part of the unit.
void Driver_AddRectangle(FMotionRectangles &Rectangles, const FLOAT *Corners)
{
    Rectangles.AddRectangle(Corners[0], Corners[1], Corners[2], Corners[3]);
    Rectangles.AddRectangle(Corners[4], Corners[5], Corners[6], Corners[7]);
}
