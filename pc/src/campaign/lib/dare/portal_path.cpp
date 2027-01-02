// portal_path.cpp -- the shortest ways of a sound through the portals of a level

#include <stdio.h>
#include <stddef.h>

#include "portal_path.h"

// PathSearch::Expand -- adds the neighbours of a place to the open places. The name is invented.
template <class T, class LIST> void PathSearch<T, LIST>::Expand(Step *from, LIST *neighbours)
{
    while (neighbours->list.GetCount()) {
        T *place = neighbours->list.GetFirstValue();
        int isKnown = 0;
        float length = place->GetDistance(from->place);
        float distance = length + from->distance;
        if (distance == 0.0f || length == 0.0f) {
            isKnown = 1;
        }
        typename SoundList<Step *>::Node *position = closed.GetFirst();
        while (position) {
            Step *step = closed.GetNext(position);
            if (step->place == place) {
                isKnown = 1;
                break;
            }
        }
        position = open.GetFirst();
        while (position) {
            typename SoundList<Step *>::Node *node = position;
            Step *step = open.GetNext(position);
            if (step->place == place && step->distance <= distance) {
                isKnown = 1;
                break;
            }
            if (step->place == place && step->distance > distance) {
                step = node->value;
                open.Remove(node);
                delete step;
            }
        }
        if (isKnown) {
            neighbours->list.RemoveFirst();
        } else {
            open.AddLast(new Step(from, place, place->GetDistance(from->place)));
            neighbours->list.RemoveFirst();
        }
    }
}

// The steps, the lists and the searches themselves
template class PathStep<PathPoint>;
template class PathStep<SoundPortal>;
template class SoundList<PathStep<PathPoint> *>;
template class SoundList<PathStep<SoundPortal> *>;
template class PathSearch<PathPoint, PathPointList>;
template class PathSearch<SoundPortal, PortalList>;

// PointPathSearch::ExpandNearest -- goes on from the nearest open point. The name is invented.
void PointPathSearch::ExpandNearest(SoundZone *zone)
{
    SoundList<Step *>::Node *nearest = 0;
    float distance = 1e30f;
    PathPointList neighbours;
    SoundList<Step *>::Node *position = open.GetFirst();
    while (position) {
        SoundList<Step *>::Node *node = position;
        Step *step = open.GetNext(position);
        if (step->distance < distance) {
            nearest = node;
            distance = step->distance;
        }
    }
    Step *step = open.GetAt(nearest);
    open.Remove(nearest);
    closed.AddLast(step);
    zone->GetNeighbours(step->place, &neighbours);
    Expand(step, &neighbours);
}

// PortalPathSearch::ExpandNearest -- goes on from the nearest open portal. The name is invented.
void PortalPathSearch::ExpandNearest(SoundLevel *)
{
    SoundList<Step *>::Node *nearest = 0;
    float distance = 1e30f;
    PortalList neighbours;
    SoundPortal *from = 0;
    SoundList<Step *>::Node *position = open.GetFirst();
    while (position) {
        SoundList<Step *>::Node *node = position;
        Step *step = open.GetNext(position);
        if (step->distance < distance) {
            nearest = node;
            distance = step->distance;
        }
    }
    if (!nearest) {
        char text[1024];
        nearest = open.GetFirst();
        sprintf(text, "There is no path found between portal %p and %p", nearest->value->place,
            nearest->value->previous->place);
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, text, 2);
    }
    Step *step = open.GetAt(nearest);
    open.Remove(nearest);
    closed.AddLast(step);
    if (step->previous) {
        from = step->previous->place;
    }
    step->place->GetNeighbours(&neighbours, from);
    Expand(step, &neighbours);
}

// PortalPathSearch::Find -- finds the ways from one portal to all others of the level. The name is invented.
void PortalPathSearch::Find(SoundPortal *start, SoundLevel *level)
{
    PortalList neighbours;
    PathPointList points;
    Step *first = new Step(0, start, 0.0f);
    open.AddFirst(first);
    start->GetNeighbours(&neighbours, 0);
    Expand(first, &neighbours);
    while (open.GetCount()) {
        ExpandNearest(level);
    }
    SoundList<Step *>::Node *position = closed.GetFirst();
    while (position) {
        Step *step = closed.GetNext(position);
        Step *second = step;
        if (!step->previous) {
            level->routes[step->place->index][step->place->index].distance = 0.0f;
            level->routes[step->place->index][step->place->index].next = step->place;
        } else {
            while (second->previous->place != start) {
                second = second->previous;
            }
            level->routes[start->index][step->place->index].next = second->place;
            level->routes[start->index][step->place->index].distance = step->distance;
            SoundZone *zone = start->GetSharedZone(second->place);
            zone->FindPoints(start->position, second->place->position, &points);
            if (points.list.GetCount() > 0) {
                zone->FindRoute(start, second->place, &level->routes[start->index][step->place->index].unk_34, 0, 0);
                points.DeleteAll();
            }
            level->routes[start->index][step->place->index].points.AddLast(step->place->position);
            level->routes[start->index][step->place->index].points.AddFirst(start->position);
            if (start->index == step->place->index) {
                level->routes[start->index][step->place->index].distance = 0.0f;
                level->routes[start->index][step->place->index].next = start;
            }
        }
    }
    while (closed.GetCount()) {
        delete closed.RemoveFirst();
    }
}
