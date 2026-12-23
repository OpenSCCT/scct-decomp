/* sndldmap.c -- functions at file offsets 0x73d610 to 0x73d920. */

#include "bank_layout.h"
#include "snderr.h"

/* An event of the loaded maps by editor identifier (sndldmap.c) */

/* fn_pGetEventPointerFromEdId_Map: searches the events of one map, common or localised */
static __forceinline SND_tdstBlockEvent *fn_pGetEventPointerFromEdId_Map(unsigned long ulEdId,
                                                                         int bMapFix,
                                                                         int bLocalised)
{
    tdstMapMem *pstMapMem;
    tdstMapHeader *pstMapHeader;
    tdstBlockEventList *pstBlockEventList;
    SND_tdstBlockEvent *pstBlockEvent;
    long i;
    pstMapMem = bMapFix ? &gs_stMapFix : &gs_stCurrentMap;
    pstMapHeader = bLocalised ? pstMapMem->stLoc.pstMapHeader : pstMapMem->stNLoc.pstMapHeader;
    if (pstMapHeader) {
        pstBlockEventList = &pstMapHeader->stBlockEventList;
        if (pstBlockEventList) {
            pstBlockEvent = pstBlockEventList->hFirstElementOpt;
            for (i = 0; i < pstBlockEventList->lNumberOfElementsOpt; ++i, ++pstBlockEvent)
                if (pstBlockEvent->Id == ulEdId)
                    return pstBlockEvent;
        }
    }
    return 0;
}

/* SND_fn_hGetSoundEventHandleFromEditorId_Map: the fixed map first, then the current one;
   then the same for the current language when the project is localised */
SND_tdstBlockEvent *__cdecl SND_fn_hGetSoundEventHandleFromEditorId_Map(unsigned long ulEdId)
{
    SND_tdstBlockEvent *pstBlockEvent;
    if ((pstBlockEvent = fn_pGetEventPointerFromEdId_Map(ulEdId, 1, 0)) != 0)
        return pstBlockEvent;
    if ((pstBlockEvent = fn_pGetEventPointerFromEdId_Map(ulEdId, 0, 0)) != 0)
        return pstBlockEvent;
    if (g_stProjectDesc.bLocalised) {
        if ((pstBlockEvent = fn_pGetEventPointerFromEdId_Map(ulEdId, 1, 1)) != 0)
            return pstBlockEvent;
        if ((pstBlockEvent = fn_pGetEventPointerFromEdId_Map(ulEdId, 0, 1)) != 0)
            return pstBlockEvent;
    }
    return 0;
}

/* A resource of the loaded maps by editor identifier (sndldmap.c) */

/* Searches one list of resources. */
static tdstBlockResourceMem *find_resource(tdstBlockResMemList *pstBlockResMemList, unsigned long ulEdId)
{
    long i;
    tdstBlockResourceMem *pstBlockResMem = pstBlockResMemList->hFirstElementOpt;
    for (i = 0; i < pstBlockResMemList->lNumberOfElementsOpt; ++i, ++pstBlockResMem)
        if (pstBlockResMem->Id == ulEdId)
            return pstBlockResMem;
    return 0;
}

/* SND_fn_pstGetResFromEdIdSnd_Map: the current map first, then the fixed one; in each, the
   common data before the current language's */
tdstBlockResourceMem *__stdcall SND_fn_pstGetResFromEdIdSnd_Map(unsigned long ulEdId)
{
    tdstBlockResourceMem *pstBlockResMem;
    if (gs_stCurrentMap.bLoaded) {
        if ((pstBlockResMem = find_resource(&gs_stCurrentMap.stNLoc.stBlockResMemList, ulEdId)) != 0)
            return pstBlockResMem;
        if ((pstBlockResMem = find_resource(&gs_stCurrentMap.stLoc.stBlockResMemList, ulEdId)) != 0)
            return pstBlockResMem;
    }
    if (gs_stMapFix.bLoaded) {
        if ((pstBlockResMem = find_resource(&gs_stMapFix.stNLoc.stBlockResMemList, ulEdId)) != 0)
            return pstBlockResMem;
        if ((pstBlockResMem = find_resource(&gs_stMapFix.stLoc.stBlockResMemList, ulEdId)) != 0)
            return pstBlockResMem;
    }
    return 0;
}

/* Resources and events of the loaded maps by binary identifier (sndldmap.c) */

/* A binary identifier holds an index in its low 16 bits; bit 31 chooses the current map over
   the fixed one and bit 30 the data of the current language. */

/* SND_fn_pGetBinRes_Map */
tdstBlockResourceMem *__stdcall SND_fn_pGetBinRes_Map(unsigned long _ulBinId)
{
    tdstMapMem *pstMapMem;
    tdstBlockResMemList *pstBlockResMemList;
    unsigned long ulBinId = _ulBinId;
    unsigned long bLocalised;
    tdstBlockResourceMem *pstBlockResMem;
    if (ulBinId == (unsigned long)-2)
        return 0;
    pstMapMem = (ulBinId >> 31) ? &gs_stCurrentMap : &gs_stMapFix;
    bLocalised = (ulBinId >> 30) & 1;
    ulBinId &= 0xffff;
    pstBlockResMemList = bLocalised ? &pstMapMem->stLoc.stBlockResMemList : &pstMapMem->stNLoc.stBlockResMemList;
    pstBlockResMem = pstBlockResMemList->hFirstElementOpt + ulBinId;
    if (!pstBlockResMem)
        SND_fn_vDisplayError(E_uwSndGenericWarning, "ERROR: Cannot find block resource memory");
    return pstBlockResMem;
}

/* SND_fn_pGetBinEvent_Map */
SND_tdstBlockEvent *__cdecl SND_fn_pGetBinEvent_Map(unsigned long _ulBinId)
{
    tdstMapMem *pstMapMem;
    tdstBlockEventList *pstBlockEventList;
    unsigned long ulBinId = _ulBinId;
    unsigned long bLocalised;
    SND_tdstBlockEvent *pstBlockEvent;
    pstMapMem = (ulBinId >> 31) ? &gs_stCurrentMap : &gs_stMapFix;
    bLocalised = (ulBinId >> 30) & 1;
    ulBinId &= 0xffff;
    pstBlockEventList = bLocalised ? &pstMapMem->stLoc.pstMapHeader->stBlockEventList
                                   : &pstMapMem->stNLoc.pstMapHeader->stBlockEventList;
    pstBlockEvent = pstBlockEventList->hFirstElementOpt + ulBinId;
    if (!pstBlockEvent)
        SND_fn_vDisplayError(E_uwSndGenericWarning, "ERROR: Cannot find block event.");
    return pstBlockEvent;
}
