// zone_columns.h -- the outline of a sound zone, cut into columns. It tells whether a straight line
// hits a wall of the zone. All names are invented.
#ifndef CAMPAIGN_LIB_DARE_ZONE_COLUMNS_H
#define CAMPAIGN_LIB_DARE_ZONE_COLUMNS_H

#include <stddef.h>

#include "sound_library.h"
#include "sound_list.h"

// The base of the zone classes: memory of the sound library.
class ZoneObject {
public:
    ZoneObject() {}
    virtual ~ZoneObject() {}

    void *operator new(size_t size) { return SND_fn_pvMallocSnd(size); }
    void operator delete(void *memory) { SND_fn_vFreeSnd(memory); }
    void *operator new[](size_t size) { return SND_fn_pvMallocSnd(size); }
    void operator delete[](void *memory) { SND_fn_vFreeSnd(memory); }
};

// A corner of the outline, seen from above.
class ZoneCorner : public ZoneObject {
public:
    ZoneCorner()                                                                        // 0x475540
    {
        x = 0.0f;
        y = 0.0f;
    }
    ZoneCorner(const ZoneCorner &other) : ZoneObject(other)                             // 0x47ac30
    {
        x = other.x;
        y = other.y;
    }

    bool operator==(const ZoneCorner &other) const                                      // 0x47c3f0
    {
        return x == other.x && y == other.y;
    }
    bool operator!=(const ZoneCorner &other) const                                      // 0x475570
    {
        return x != other.x || y != other.y;
    }

    float x;                        // +0x04
    float y;                        // +0x08
};

// A wall between two corners. It lies on the line y = slope * x + offset.
class ZoneEdge : public ZoneObject {
public:
    ZoneEdge()                                                                          // 0x4756a0
    {
        slope = 0.0f;
        offset = 0.0f;
    }

    // SetLine -- works out the line through the two corners.
    void SetLine()
    {
        slope = (end.y - start.y) / (end.x - start.x);
        offset = start.y - slope * start.x;
    }

    // GetY -- the y of the line at an x.
    float GetY(float x) const { return slope * x + offset; }

    ZoneCorner start;               // +0x04: the corner with the lower x
    ZoneCorner end;                 // +0x10
    float slope;                    // +0x1c
    float offset;                   // +0x20
};

// The walls of a zone.
class ZoneEdgeList : public ZoneObject {
public:
    ZoneEdgeList();
    virtual ~ZoneEdgeList();                                                            // 0x47abd0

    void Add(const ZoneEdge &edge);
    int Sort();
    ZoneEdge *GetSorted(int *sortedCountOut, int isHandedOver);

    int count;                      // +0x04
    int capacity;                   // +0x08
    int sortedCount;                // +0x0c
    ZoneEdge *edges;                // +0x10
    ZoneEdge *sorted;               // +0x14: the same walls from left to right
};

enum CrossingKind {
    CROSSING_START = 0,             // the wall starts in the column
    CROSSING_THROUGH = 1,           // the wall goes through the column
    CROSSING_END = 2                // the wall ends in the column
};

// The point at which a wall meets a column.
struct ColumnCrossing {
    int next;                       // +0x00: the number of the crossing in the next column
    int edge;                       // +0x04: the number of the wall
    int kind;                       // +0x08
    float y;                        // +0x0c
};

// A wall that runs along a column.
struct ColumnWall {
    int edge;                       // +0x00: the number of the wall
    float low;                      // +0x04
    float high;                     // +0x08
};

typedef SoundList<ColumnCrossing *> CrossingList;
typedef SoundList<ColumnWall *> WallList;

// VIEW: part of SoundList, to be joined with sound_list.h
class CrossingListMethods : public CrossingList {
public:
    void InsertBefore(Node *position, ColumnCrossing *crossing);                        // 0x47b8c0
};

class WallListMethods : public WallList {
public:
    void InsertBefore(Node *position, ColumnWall *wall);                                // 0x47b7c0
};

// All that lies at one x. While the columns are built, the two arrays are lists.
class ZoneColumn {
public:
    ZoneColumn();
    virtual ~ZoneColumn();

    void SetX(float newX);

    float y;                        // +0x04: where the line that is tested meets the column
    float x;                        // +0x08
    int crossingCount;              // +0x0c
    int wallCount;                  // +0x10
    union {                         // +0x14
        ColumnCrossing *crossings;
        CrossingList *crossingList;
    };
    union {                         // +0x18
        ColumnWall *walls;
        WallList *wallList;
    };
};

typedef SoundList<ZoneColumn *> ColumnList;

class ColumnListMethods : public ColumnList {
public:
    void InsertBefore(Node *position, ZoneColumn *column);                              // 0x47b9c0
};

// The columns of a zone.
class ZoneColumns : public ZoneObject {
public:
    ZoneColumns();
    virtual ~ZoneColumns();                                                             // 0x47b460

    int Build(ZoneEdge *newEdges, int newEdgeCount);
    int IsBlocked(ZoneEdge *line);

private:
    void LinkCrossings();
    void Clear();
    ColumnList::Node *FindColumn(float x, ColumnList *list);
    void AddWall(WallList *list, ColumnWall *wall);
    void AddCrossing(CrossingList *list, ColumnCrossing *crossing);
    void AddColumn(ColumnList *list, ZoneColumn *column);
    int StoreColumns(ColumnList *list);
    int MakeColumns(ColumnList *list);
    int AddPassingWalls(ColumnList *list);
    void DeleteColumns(ColumnList *list);

    int TouchesEnd(int edge, const ZoneEdge *line);
    int MissesEnds(int edge, const ZoneEdge *line);
    // SkipColumns -- the first column from a number on that does not lie before an x.
    __forceinline int SkipColumns(int i, float x)
    {
        while (columns[i].x < x && i < lastColumn) {
            i++;
        }
        return i;
    }

    int HitsCrossing(ZoneColumn *column, const ZoneEdge *line);
    int FindFirstColumn(const ZoneEdge *line, int *column);
    void FindColumns(const ZoneEdge *line, int *before, int *after, int *first, int *last);
    int IsUprightBlockedInColumn(ZoneColumn *column, const ZoneEdge *line);
    int HitsWall(ZoneColumn *column, const ZoneEdge *line);
    int IsBlockedAtEnd(ZoneColumn *from, ZoneColumn *to, const ZoneEdge *line);
    int IsBlockedBetween(ZoneColumn *from, ZoneColumn *to, const ZoneEdge *line);
    int SortEnds(ZoneEdge *line);
    int IsUprightBlocked(const ZoneEdge *line);
    int IsSlantedBlocked(const ZoneEdge *line, int before, int after, int first, int last);

public:
    int columnCount;                // +0x04
    int edgeCount;                  // +0x08
    int lastColumn;                 // +0x0c
    ZoneColumn *columns;            // +0x10
    ZoneEdge *edges;                // +0x14
};

#endif
