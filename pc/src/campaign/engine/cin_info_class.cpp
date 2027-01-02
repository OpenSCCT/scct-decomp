// cin_info_class.cpp -- how the object that plays the cameras of a scene is constructed
#include "../object/class.h"
#include "../math/bspline.h"

// VIEW: FBSpline with its constructor, to be joined with math/bspline.h
struct FBSplineCurve : public FBSpline {
    FBSplineCurve();                                    // 0x400e50
};

// VIEW: part of UECinInfo, to be joined with cin_info.h
class UECinInfo : public UObject {
public:
    UECinInfo();
    virtual void VirtualSlot24(INT, INT);
    static void InternalConstructor(void *Place);

    DWORD unk_28[3];
    FBSplineCurve CinPlay;                              // 0x34

    DECLARE_LAZY_CLASS_IN(UECinInfo, L"Engine")
};

// UECinInfo::UECinInfo
UECinInfo::UECinInfo() {}

// UECinInfo::InternalConstructor: the entry of the class registration that constructs an object in its place
void UECinInfo::InternalConstructor(void *Place)
{
    new(Place) UECinInfo;
}
