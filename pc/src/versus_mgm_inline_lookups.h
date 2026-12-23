#ifndef VERSUS_MGM_INLINE_LOOKUPS_H
#define VERSUS_MGM_INLINE_LOOKUPS_H

#include "versus_mgm_files.h"
#include "versus_mgm_children.h"

__forceinline MgmChild *MgmArea::GetChild(MgmId Id)
{
    return FindChild(Id);
}

__forceinline MgmChild *MgmArea::GetChild(const ANSICHAR *Name)
{
    return GetChild(MgmNameId(Name));
}

__forceinline MgmMaterial *MgmPackage::GetMaterial(const ANSICHAR *Name)
{
    return FindMaterial(MgmNameId(Name));
}

#endif
