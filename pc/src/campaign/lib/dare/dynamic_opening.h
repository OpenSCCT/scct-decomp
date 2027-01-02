// dynamic_opening.h -- a door, a window or any other opening whose state the game changes
#ifndef CAMPAIGN_LIB_DARE_DYNAMIC_OPENING_H
#define CAMPAIGN_LIB_DARE_DYNAMIC_OPENING_H

#include "sound_propagation.h"

// All names of this file are invented.

// How the game describes an opening it adds.
struct OpeningParam {
    SNDZone *first_zone;
    SNDZone *second_zone;
    float start_x;
    float start_y;
    float end_x;
    float end_y;
    float state;
    long user;
    long id;
};

class DynamicOpening : public SoundPoint, public SoundObject {
public:
    DynamicOpening();
    ~DynamicOpening();
    virtual void GetNodes(SNDZone *zone, NodeDistanceList *found);
    int Init(OpeningParam param);
    SNDZone *GetSharedZone(const DynamicOpening *other) const
    {
        if (zones[0] == other->zones[0] || zones[0] == other->zones[1]) {
            return zones[0];
        }
        if (zones[1] == other->zones[0] || zones[1] == other->zones[1]) {
            return zones[1];
        }
        return 0;
    }
    float GetDistance(DynamicOpening *other);
    void GetNeighbours(OpeningList *found, DynamicOpening *from);

    NodeDistanceList side_nodes[2];
    SNDZone *zones[2];
    long id;
    PathNode center;
    PathNode start;
    PathNode end;
    float state;
    long user;
    float unk_100;
    unsigned long number;
};

#endif
