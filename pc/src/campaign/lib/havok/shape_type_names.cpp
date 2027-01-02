// shape_type_names.cpp -- the names of the types of shapes, for the texts of the dispatcher
//
// The names of the types are the library's own; the function returns them as texts.
#include "collision_dispatcher_views.h"

// VIEW: part of hkShapeType with the library's names, to be joined with collision_dispatcher.h
enum hkNamedShapeType {
    HK_SHAPE_ALL = -1,
    HK_SHAPE_CONVEX = 1,
    HK_SHAPE_COLLECTION = 2,
    HK_SHAPE_BV_TREE = 3,
    HK_SHAPE_SPHERE = 4,
    HK_SHAPE_TRIANGLE = 5,
    HK_SHAPE_BOX = 6,
    HK_SHAPE_CAPSULE = 7,
    HK_SHAPE_CONVEX_VERTICES = 8,
    HK_SHAPE_MULTI_SPHERE = 9,
    HK_SHAPE_LIST = 10,
    HK_SHAPE_TRIANGLE_COLLECTION = 11,
    HK_SHAPE_MULTI_RAY = 12,
    HK_SHAPE_HEIGHT_FIELD = 13,
    HK_SHAPE_SAMPLED_HEIGHT_FIELD = 14,
    HK_SHAPE_TRI_PATCH = 15,
    HK_SHAPE_SPHERE_REP = 16,
    HK_SHAPE_BV = 17,
    HK_SHAPE_PLANE = 18,
    HK_SHAPE_MOPP = 19,
    HK_SHAPE_TRANSFORM = 21,
    HK_SHAPE_PHANTOM_CALLBACK = 22,
    HK_SHAPE_UTILITY_CONVEX_SWEEP = 23,
    HK_SHAPE_USER0 = 24,
    HK_SHAPE_USER1 = 25,
    HK_SHAPE_USER2 = 26,
    HK_SHAPE_USER3 = 27,
    HK_SHAPE_USER4 = 28,
    HK_SHAPE_USER5 = 29,
    HK_SHAPE_USER6 = 30,
    HK_SHAPE_USER7 = 31
};

// Returns the name of a type of shapes. The name of the function is invented.
const char* hkGetShapeTypeName(int type)
{
    switch (type) {
    case HK_SHAPE_ALL:
        return "HK_SHAPE_ALL";
    case HK_SHAPE_CONVEX:
        return "HK_SHAPE_CONVEX";
    case HK_SHAPE_COLLECTION:
        return "HK_SHAPE_COLLECTION";
    case HK_SHAPE_BV_TREE:
        return "HK_SHAPE_BV_TREE";
    case HK_SHAPE_SPHERE:
        return "HK_SHAPE_SPHERE";
    case HK_SHAPE_TRIANGLE:
        return "HK_SHAPE_TRIANGLE";
    case HK_SHAPE_BOX:
        return "HK_SHAPE_BOX";
    case HK_SHAPE_CAPSULE:
        return "HK_SHAPE_CAPSULE";
    case HK_SHAPE_CONVEX_VERTICES:
        return "HK_SHAPE_CONVEX_VERTICES";
    case HK_SHAPE_MULTI_SPHERE:
        return "HK_SHAPE_MULTI_SPHERE";
    case HK_SHAPE_LIST:
        return "HK_SHAPE_LIST";
    case HK_SHAPE_TRIANGLE_COLLECTION:
        return "HK_SHAPE_TRIANGLE_COLLECTION";
    case HK_SHAPE_MULTI_RAY:
        return "HK_SHAPE_MULTI_RAY";
    case HK_SHAPE_HEIGHT_FIELD:
        return "HK_SHAPE_HEIGHT_FIELD";
    case HK_SHAPE_SAMPLED_HEIGHT_FIELD:
        return "HK_SHAPE_SAMPLED_HEIGHT_FIELD";
    case HK_SHAPE_SPHERE_REP:
        return "HK_SHAPE_SPHERE_REP";
    case HK_SHAPE_TRI_PATCH:
        return "HK_SHAPE_TRI_PATCH";
    case HK_SHAPE_BV:
        return "HK_SHAPE_BV";
    case HK_SHAPE_PLANE:
        return "HK_SHAPE_PLANE";
    case HK_SHAPE_MOPP:
        return "HK_SHAPE_MOPP";
    case HK_SHAPE_TRANSFORM:
        return "HK_SHAPE_TRANSFORM";
    case HK_SHAPE_PHANTOM_CALLBACK:
        return "HK_SHAPE_PHANTOM_CALLBACK";
    case HK_SHAPE_UTILITY_CONVEX_SWEEP:
        return "HK_SHAPE_UTILITY_CONVEX_SWEEP";
    case HK_SHAPE_USER0:
        return "HK_SHAPE_USER0";
    case HK_SHAPE_USER1:
        return "HK_SHAPE_USER1";
    case HK_SHAPE_USER2:
        return "HK_SHAPE_USER2";
    case HK_SHAPE_USER3:
        return "HK_SHAPE_USER3";
    case HK_SHAPE_USER4:
        return "HK_SHAPE_USER4";
    case HK_SHAPE_USER5:
        return "HK_SHAPE_USER5";
    case HK_SHAPE_USER6:
        return "HK_SHAPE_USER6";
    case HK_SHAPE_USER7:
        return "HK_SHAPE_USER7";
    default:
        return "unknown";
    }
}
