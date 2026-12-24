// named_resources.cpp -- the resources that a sound project names by their identifiers

#include "project_info.h"

extern "C" {
#include "bank_layout.h"
}

// All names are invented.
static NamedResourceList GNamedResources;

// GetNamedResource: a resource the project names by its identifier
NamedResource *GetNamedResource(long id)
{
    NamedResource *item = GNamedResources.items;

    for (long i = 0; i < GNamedResources.count; i++, item++) {
        if (item->id == id) {
            return item;
        }
    }
    return 0;
}

// ResolveNamedResources: finds the resources that the project names by their identifiers
void ResolveNamedResources()
{
    NamedResource *item = GNamedResources.items;

    for (long i = 0; i < GNamedResources.count; i++, item++) {
        item->resource = SND_fn_pstGetResFromEdIdSnd(item->resource_id);
    }
}
