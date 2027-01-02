// aabb_tree_groups.cpp -- AABT: turns the objects of a name in the level's tree on and off
#include "../core/containers.h"
#include "../object/object.h"

class AABTNode;

// VIEW: an object of the level's tree, to be joined with AABTObject of world_tree_views.h. The names are invented.
class AABTNamedObject {
public:
    void *Table;
    INT   Number;                       // 0x04
    DWORD Flags;                        // 0x08
    FName Name;                         // 0x0c

    FName GetName() const;                                      // 0x1edfb0
    void SetFlag(UBOOL bSet);                                   // 0x1edff0: the flag 0x40
};

// VIEW: the start of AABT, to be joined with world_tree_views.h
class AABTNamedObjects {
public:
    void                      *Table;
    AABTNode                  *Root;    // 0x04
    TArray<AABTNamedObject *>  Objects; // 0x08

    void SetFlag(FName Name, UBOOL bSet);                       // 0x1e2750
};

// AABTNamedObjects::SetFlag: sets or clears the flag of all objects of a name. The name is invented.
void AABTNamedObjects::SetFlag(FName Name, UBOOL bSet)
{
    if (Name != NAME_None) {
        for (INT i = 0; i < Objects.Num(); i++) {
            if (Objects(i)->GetName() == Name)
                Objects(i)->SetFlag(bSet);
        }
    }
}
