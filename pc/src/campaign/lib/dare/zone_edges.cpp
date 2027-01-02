// zone_edges.cpp -- the walls of a sound zone, sorted from left to right

#include <string.h>

#include "zone_columns.h"

// ZoneEdgeList::ZoneEdgeList -- an empty list. The name is invented.
ZoneEdgeList::ZoneEdgeList()
{
    count = 0;
    capacity = 0;
    sortedCount = 0;
    edges = 0;
    sorted = 0;
}

// ZoneEdgeList::Add -- adds a wall. The array grows by ten walls. The name is invented.
void ZoneEdgeList::Add(const ZoneEdge &edge)
{
    if (count == capacity) {
        capacity += 10;
        ZoneEdge *bigger = new ZoneEdge[capacity];
        for (int i = 0; i < count; i++) {
            bigger[i] = edges[i];
        }
        delete[] edges;
        edges = bigger;
    }
    edges[count++] = edge;
}

// ZoneEdgeList::Sort -- makes the sorted copy of the walls. The name is invented.
int ZoneEdgeList::Sort()
{
    if (sorted) {
        delete[] sorted;
        sorted = 0;
    }
    sortedCount = count;
    if (sortedCount) {
        sorted = new ZoneEdge[sortedCount];
        int *isTaken = new int[sortedCount];
        ZoneCorner lowest;
        memset(isTaken, 0, sortedCount * sizeof(int));
        int i;
        for (i = 0; i < sortedCount; i++) {
            if (edges[i].start.x > edges[i].end.x) {
                ZoneCorner corner = edges[i].start;
                edges[i].start = edges[i].end;
                edges[i].end = corner;
            }
        }
        for (i = 0; i < sortedCount; i++) {
            int isFound = 0;
            int best = 0;
            for (int j = 0; j < sortedCount; j++) {
                if (!isTaken[j]) {
                    if (!isFound) {
                        lowest = edges[j].start;
                        isFound = 1;
                        best = j;
                    } else if (lowest.x > edges[j].start.x
                        || (lowest.x == edges[j].start.x && lowest.y > edges[j].start.y)) {
                        lowest = edges[j].start;
                        best = j;
                    }
                }
            }
            isTaken[best] = 1;
            sorted[i] = edges[best];
            sorted[i].SetLine();
        }
        delete[] isTaken;
    }
    return 1;
}

// ZoneEdgeList::GetSorted -- the sorted walls and their number. The caller may take them over.
// The name is invented.
ZoneEdge *ZoneEdgeList::GetSorted(int *sortedCountOut, int isHandedOver)
{
    if (!Sort()) {
        *sortedCountOut = 0;
        return 0;
    }
    ZoneEdge *result = sorted;
    *sortedCountOut = sortedCount;
    if (isHandedOver) {
        edges = 0;
        sorted = 0;
        capacity = 0;
        sortedCount = 0;
    }
    return result;
}
