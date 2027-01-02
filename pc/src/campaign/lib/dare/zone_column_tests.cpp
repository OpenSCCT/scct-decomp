// zone_column_tests.cpp -- tests whether a straight line hits a wall of a sound zone

#include "zone_columns.h"

// ZoneColumns::FindFirstColumn -- finds the column at the start of a line or the one before it.
// Returns 1 if the line starts in the column. The name is invented.
int ZoneColumns::FindFirstColumn(const ZoneEdge *line, int *column)
{
    int i = SkipColumns(0, line->start.x);
    *column = i;
    if (columns[i].x != line->start.x && i) {
        *column = i - 1;
        return 0;
    }
    return 1;
}

// ZoneColumns::FindColumns -- finds the columns around and within a line. The name is invented.
void ZoneColumns::FindColumns(const ZoneEdge *line, int *before, int *after, int *first, int *last)
{
    int i = SkipColumns(0, line->start.x);
    *first = i;
    *before = i;
    if (columns[i].x != line->start.x && i) {
        *before = i - 1;
    }
    i = SkipColumns(i, line->end.x);
    *after = i;
    *last = i;
    if (columns[i].x > line->end.x) {
        *last = i - 1;
    }
}

// ZoneColumns::MissesEnds -- whether a wall and a line have no corner in common. The name is invented.
int ZoneColumns::MissesEnds(int edge, const ZoneEdge *line)
{
    return edges[edge].start != line->start && edges[edge].start != line->end && edges[edge].end != line->start
        && edges[edge].end != line->end;
}

// ZoneColumns::TouchesEnd -- whether a wall and a line have a corner in common. The name is invented.
int ZoneColumns::TouchesEnd(int edge, const ZoneEdge *line)
{
    return edges[edge].start == line->start || edges[edge].start == line->end || edges[edge].end == line->start
        || edges[edge].end == line->end;
}

// ZoneColumns::IsUprightBlockedInColumn -- whether an upright line within a column hits a wall.
// The name is invented.
int ZoneColumns::IsUprightBlockedInColumn(ZoneColumn *column, const ZoneEdge *line)
{
    int i;
    for (i = 0; i < column->wallCount; i++) {
        ColumnWall *wall = &column->walls[i];
        if (!(wall->low >= line->end.y || wall->high <= line->start.y) && !TouchesEnd(wall->edge, line)) {
            return 1;
        }
    }
    for (i = 0; i < column->crossingCount; i++) {
        ColumnCrossing *crossing = &column->crossings[i];
        if ((crossing->kind == CROSSING_THROUGH && crossing->y >= line->start.y && crossing->y <= line->end.y)
            || (crossing->kind != CROSSING_THROUGH && crossing->y > line->start.y && crossing->y < line->end.y)) {
            return 1;
        }
    }
    return 0;
}

// ZoneColumns::HitsWall -- whether a line hits a wall that runs along a column. The name is invented.
int ZoneColumns::HitsWall(ZoneColumn *column, const ZoneEdge *line)
{
    for (int i = 0; i < column->wallCount; i++) {
        ColumnWall *wall = &column->walls[i];
        if (column->y >= wall->low && column->y <= wall->high && MissesEnds(wall->edge, line)) {
            return 1;
        }
    }
    return 0;
}

// ZoneColumns::IsBlockedBetween -- whether a line hits a wall between two neighbouring columns or in
// the second one. The name is invented.
int ZoneColumns::IsBlockedBetween(ZoneColumn *from, ZoneColumn *to, const ZoneEdge *line)
{
    if (HitsWall(to, line)) {
        return 1;
    }
    for (int i = 0; i < from->crossingCount; i++) {
        if (from->crossings[i].kind != CROSSING_END) {
            if ((from->crossings[i].y - from->y) * (to->crossings[from->crossings[i].next].y - to->y) <= 0.0f
                && MissesEnds(from->crossings[i].edge, line)) {
                return 1;
            }
        }
    }
    return 0;
}

// ZoneColumns::SortEnds -- puts the left end of a line first. Returns whether the line is upright.
// The name is invented.
int ZoneColumns::SortEnds(ZoneEdge *line)
{
    if (line->end.x < line->start.x || (line->end.x == line->start.x && line->end.y < line->start.y)) {
        ZoneCorner corner = line->start;
        line->start = line->end;
        line->end = corner;
    }
    return line->end.x == line->start.x;
}

// ZoneColumns::IsUprightBlocked -- whether an upright line hits a wall. The name is invented.
int ZoneColumns::IsUprightBlocked(const ZoneEdge *line)
{
    int column;
    if (FindFirstColumn(line, &column)) {
        return IsUprightBlockedInColumn(&columns[column], line);
    }
    return HitsCrossing(&columns[column], line);
}

// ZoneColumns::IsBlocked -- whether a line hits a wall of the zone. The name is invented.
int ZoneColumns::IsBlocked(ZoneEdge *line)
{
    int isUpright = SortEnds(line);
    if (line->start.x > columns[columnCount - 1].x || line->end.x < columns[0].x) {
        return 0;
    }
    if (isUpright) {
        return IsUprightBlocked(line);
    }
    int before;
    int after;
    int first;
    int last;
    FindColumns(line, &before, &after, &first, &last);
    return IsSlantedBlocked(line, before, after, first, last);
}
