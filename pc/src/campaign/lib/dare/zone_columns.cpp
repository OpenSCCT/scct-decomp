// zone_columns.cpp -- cuts the outline of a sound zone into columns

#include "zone_columns.h"

// ZoneColumn::ZoneColumn -- an empty column. The name is invented.
ZoneColumn::ZoneColumn()
{
    y = 0.0f;
    x = 0.0f;
    crossingCount = 0;
    wallCount = 0;
    crossings = 0;
    walls = 0;
}

// ZoneColumn::~ZoneColumn -- deletes the crossings and the walls.
ZoneColumn::~ZoneColumn()
{
    if (walls) {
        delete[] walls;
    }
    if (crossings) {
        delete[] crossings;
    }
}

// ZoneColumn::SetX -- places the column. The name is invented.
void ZoneColumn::SetX(float newX)
{
    x = newX;
}

// ZoneColumns::LinkCrossings -- tells each crossing where its wall meets the next column. The name is invented.
void ZoneColumns::LinkCrossings()
{
    for (int i = 0; i < columnCount; i++) {
        for (int j = 0; j < columns[i].crossingCount; j++) {
            ColumnCrossing *crossing = &columns[i].crossings[j];
            if (columns[i].crossings[j].kind != CROSSING_END) {
                for (int k = 0; k < columns[i + 1].crossingCount; k++) {
                    if (columns[i + 1].crossings[k].edge == columns[i].crossings[j].edge) {
                        crossing->next = k;
                        break;
                    }
                }
            }
        }
    }
}

// ZoneColumns::Clear -- deletes the columns. The name is invented.
void ZoneColumns::Clear()
{
    delete[] columns;
    columns = 0;
    columnCount = 0;
    lastColumn = -1;
}

// ZoneColumns::FindColumn -- the position of the column at an x, or 0. The name is invented.
ColumnList::Node *ZoneColumns::FindColumn(float x, ColumnList *list)
{
    ColumnList::Node *position = list->GetFirst();
    while (position) {
        ColumnList::Node *node = position;
        if (list->GetNext(position)->x == x) {
            return node;
        }
    }
    return 0;
}

// ZoneColumns::StoreColumns -- copies the lists into arrays. The name is invented.
int ZoneColumns::StoreColumns(ColumnList *list)
{
    columnCount = list->GetCount();
    lastColumn = columnCount - 1;
    if (!columnCount) {
        return 0;
    }
    columns = new ZoneColumn[columnCount];
    if (!columns) {
        return 0;
    }
    int i = 0;
    ColumnList::Node *position = list->GetFirst();
    while (position) {
        ZoneColumn *column = list->GetNext(position);
        WallList *wallList = column->wallList;
        CrossingList *crossingList = column->crossingList;
        columns[i].x = column->x;
        columns[i].crossingCount = crossingList->GetCount();
        columns[i].wallCount = wallList->GetCount();
        if (columns[i].crossingCount) {
            columns[i].crossings = new ColumnCrossing[columns[i].crossingCount];
            if (!columns[i].crossings) {
                return 0;
            }
        } else {
            columns[i].crossings = 0;
        }
        int j = 0;
        CrossingList::Node *crossing = crossingList->GetFirst();
        while (crossing) {
            columns[i].crossings[j++] = *crossingList->GetNext(crossing);
        }
        if (columns[i].wallCount) {
            columns[i].walls = new ColumnWall[columns[i].wallCount];
            if (!columns[i].walls) {
                return 0;
            }
        } else {
            columns[i].walls = 0;
        }
        j = 0;
        WallList::Node *wall = wallList->GetFirst();
        while (wall) {
            columns[i].walls[j++] = *wallList->GetNext(wall);
        }
        i++;
    }
    return 1;
}

// ZoneColumns::~ZoneColumns -- deletes the columns.
ZoneColumns::~ZoneColumns()
{
    Clear();
}

// ZoneColumns::AddWall -- adds a wall to a list that is sorted by the lower end. The name is invented.
void ZoneColumns::AddWall(WallList *list, ColumnWall *wall)
{
    WallList::Node *position = list->GetFirst();
    while (position) {
        WallList::Node *node = position;
        if (list->GetNext(position)->low > wall->low) {
            ((WallListMethods *)list)->InsertBefore(node, wall);
            return;
        }
    }
    list->AddLast(wall);
}

// ZoneColumns::AddCrossing -- adds a crossing to a list that is sorted by y. The name is invented.
void ZoneColumns::AddCrossing(CrossingList *list, ColumnCrossing *crossing)
{
    CrossingList::Node *position = list->GetFirst();
    while (position) {
        CrossingList::Node *node = position;
        if (list->GetNext(position)->y > crossing->y) {
            ((CrossingListMethods *)list)->InsertBefore(node, crossing);
            return;
        }
    }
    list->AddLast(crossing);
}

// ZoneColumns::AddColumn -- adds a column to a list that is sorted by x. The name is invented.
__forceinline void ZoneColumns::AddColumn(ColumnList *list, ZoneColumn *column)
{
    ColumnList::Node *position = list->GetFirst();
    while (position) {
        ColumnList::Node *node = position;
        if (list->GetNext(position)->x > column->x) {
            ((ColumnListMethods *)list)->InsertBefore(node, column);
            return;
        }
    }
    list->AddLast(column);
}

// ZoneColumns::AddPassingWalls -- adds a crossing to each column that a wall passes. The name is invented.
int ZoneColumns::AddPassingWalls(ColumnList *list)
{
    ColumnList::Node *position = list->GetFirst();
    while (position) {
        ZoneColumn *column = list->GetNext(position);
        CrossingList *crossingList = column->crossingList;
        CrossingList::Node *crossingPosition = crossingList->GetFirst();
        while (crossingPosition) {
            ColumnCrossing *crossing = crossingList->GetNext(crossingPosition);
            if (crossing->kind == CROSSING_START) {
                int edge = crossing->edge;
                ColumnList::Node *next = position;
                while (next) {
                    ZoneColumn *other = list->GetNext(next);
                    CrossingList *otherList = other->crossingList;
                    int isFound = 0;
                    CrossingList::Node *otherPosition = otherList->GetFirst();
                    while (otherPosition) {
                        if (otherList->GetNext(otherPosition)->edge == edge) {
                            isFound = 1;
                            break;
                        }
                    }
                    if (isFound) {
                        break;
                    }
                    ColumnCrossing *added = new ColumnCrossing;
                    if (!added) {
                        return 0;
                    }
                    added->edge = edge;
                    added->kind = CROSSING_THROUGH;
                    added->y = edges[edge].slope * other->x + edges[edge].offset;
                    AddCrossing(otherList, added);
                }
            }
        }
    }
    return 1;
}

// ZoneColumns::DeleteColumns -- deletes the columns of a list and their lists. The name is invented.
void ZoneColumns::DeleteColumns(ColumnList *list)
{
    while (list->GetCount()) {
        ZoneColumn *column = list->RemoveFirst();
        CrossingList *crossingList = column->crossingList;
        WallList *wallList = column->wallList;
        if (crossingList) {
            while (crossingList->GetCount()) {
                delete crossingList->RemoveFirst();
            }
            delete crossingList;
        }
        if (wallList) {
            while (wallList->GetCount()) {
                delete wallList->RemoveFirst();
            }
            delete wallList;
        }
        column->crossings = 0;
        column->walls = 0;
        delete column;
    }
}

// ZoneColumns::Build -- makes the columns from the sorted walls. The name is invented.
int ZoneColumns::Build(ZoneEdge *newEdges, int newEdgeCount)
{
    if (columns || columnCount > 0) {
        return 0;
    }
    edges = newEdges;
    edgeCount = newEdgeCount;
    ColumnList list;
    if (!MakeColumns(&list)) {
        DeleteColumns(&list);
        return 0;
    }
    if (!AddPassingWalls(&list)) {
        DeleteColumns(&list);
        return 0;
    }
    if (!StoreColumns(&list)) {
        Clear();
        DeleteColumns(&list);
        return 0;
    }
    DeleteColumns(&list);
    LinkCrossings();
    return 1;
}
