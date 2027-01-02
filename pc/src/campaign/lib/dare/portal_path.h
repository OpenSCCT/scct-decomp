// portal_path.h -- the shortest ways of a sound through the portals of a level. All names are invented.
#ifndef CAMPAIGN_LIB_DARE_PORTAL_PATH_H
#define CAMPAIGN_LIB_DARE_PORTAL_PATH_H

#include "sound_library.h"
#include "sound_list.h"

// A point that a way can pass.
class PathPoint {
public:
    float GetDistance(PathPoint *other);                                                // 0x4749b0

    unsigned char unk_0[0x1c];
    unsigned int index;             // +0x1c: the number of the point
};

class SoundPortal;

// The points next to another one. The base class is not known by name.
class PathPointList {
public:
    PathPointList();                                                                    // 0x477740
    ~PathPointList();                                                                   // 0x477760

    void DeleteAll();                                                                   // 0x476970

    void *unk_0;                    // +0x00: table of virtual functions
    SoundList<PathPoint *> list;    // +0x04
};

// The portals next to another one.
class PortalList {
public:
    PortalList();                                                                       // 0x4789c0
    ~PortalList();                                                                      // 0x4789e0

    void *unk_0;                    // +0x00: table of virtual functions
    SoundList<SoundPortal *> list;  // +0x04
};

// What is known of the way between two points.
struct PointRoute {
    PathPoint *next;                // +0x00: the number of the first point on the way
    PathPoint *previous;            // +0x04: the same for the way back
    float distance;                 // +0x08
};

// The ways between all pairs of points. Each pair stands once.
class PointRouteTable {
public:
    void SetNext(unsigned int from, unsigned int to, unsigned int next);                // 0x4748f0

    // Select -- chooses the row for the next access.
    PointRouteTable &Select(unsigned int from)
    {
        row = from;
        return *this;
    }

    // At -- the way from the point of the chosen row.
    PointRoute &At(unsigned int to)
    {
        unsigned int low;
        unsigned int high;
        if (to > row) {
            low = row;
            high = to;
        } else {
            low = to;
            high = row;
        }
        position = count * (count + 1) / 2 - (count - low) * (count - low + 1) / 2 - low + high;
        return routes[position];
    }

    unsigned int row;               // +0x00
    unsigned int position;          // +0x04
    PointRoute *routes;             // +0x08
    unsigned int count;             // +0x0c
};

// A part of the level between portals.
class SoundZone {
public:
    void FindPoints(const float *from, const float *to, PathPointList *points);         // 0x476ea0
    void GetPointsInSight(PathPoint *point, PathPointList *points);                     // 0x476ef0
    void GetNeighbours(PathPoint *point, PathPointList *points);                        // 0x477190
    float FindRoute(SoundPortal *from, SoundPortal *to, void *route, int a, int b);     // 0x478670

    unsigned char unk_0[0x38];
    PointRouteTable routes;         // +0x38
};

// An opening between two zones.
class SoundPortal {
public:
    SoundZone *GetSharedZone(SoundPortal *other);                                       // 0x475500
    float GetDistance(SoundPortal *other);                                              // 0x4788a0
    void GetNeighbours(PortalList *portals, SoundPortal *from);                         // 0x4782d0

    unsigned char unk_0[0x80];
    SoundZone *zones[2];            // +0x80
    unsigned char unk_88[4];
    float position[3];              // +0x8c
    unsigned char unk_98[0x6c];
    unsigned int index;             // +0x104
};

// What is known of the way between two portals.
struct PortalRoute {
    float distance;                 // +0x00
    unsigned char unk_4[0x30];
    unsigned int unk_34;            // +0x34
    SoundList<float *> points;      // +0x38: the points at which the way bends
    unsigned char unk_44[0x10];
    SoundPortal *next;              // +0x54: the first portal on the way
};

// The level with its zones and portals.
class SoundLevel {
public:
    unsigned char unk_0[0x170];
    PortalRoute **routes;           // +0x170
};

// One step of a way: a place and the step before it.
template <class T> class PathStep {
public:
    PathStep(PathStep *newPrevious, T *newPlace, float length)
    {
        previous = newPrevious;
        place = newPlace;
        if (newPrevious) {
            distance = length + newPrevious->distance;
        } else {
            distance = length;
        }
    }

    // IsAt -- whether the step leads to a place.
    int IsAt(T *other) { return place == other; }

    void *operator new(size_t size) { return SND_fn_pvMallocSnd(size); }
    void operator delete(void *memory) { SND_fn_vFreeSnd(memory); }

    PathStep *previous;             // +0x00
    T *place;                       // +0x04
    float distance;                 // +0x08: from the start
};

// Finds the shortest ways from one place to all others.
template <class T, class LIST> class PathSearch {
public:
    typedef PathStep<T> Step;

    void Expand(Step *from, LIST *neighbours);

    void *operator new(size_t size) { return SND_fn_pvMallocSnd(size); }
    void operator delete(void *memory) { SND_fn_vFreeSnd(memory); }

    SoundList<Step *> open;         // +0x00: places to which a way is known
    SoundList<Step *> closed;       // +0x0c: places to which the shortest way is known
};

class PointPathSearch : public PathSearch<PathPoint, PathPointList> {
public:
    void ExpandNearest(SoundZone *zone);
    void Find(PathPoint *start, SoundZone *zone);
};

class PortalPathSearch : public PathSearch<SoundPortal, PortalList> {
public:
    void ExpandNearest(SoundLevel *level);
    void Find(SoundPortal *start, SoundLevel *level);
};

#endif
