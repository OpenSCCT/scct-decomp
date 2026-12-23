/* sndmanager_resources.c -- functions at file offsets 0x758170 to 0x7596a0. */

#include "sndmanager.h"

/* Unloads sample and multitrack data (sndmanager.cpp) */

/* release_sample.
   guess: SndManager::UnloadResourceSample of the sibling builds */
void __cdecl release_sample(tdstBlockResourceMem *res, int full)
{
    unload_resource_sample(res, full);
}

/* release_sample_collection.
   guess: SndManager::UnloadResourceMultiTrack of the sibling builds */
void __cdecl release_sample_collection(tdstBlockResourceMem *res, int full)
{
    unload_resource_multitrack(res, full);
}

/* Fills a sample resource from its bank record (sndmanager.cpp) */

/* decode_sample_fields: copies the record and turns its offsets into addresses */
__declspec(noinline) void __cdecl decode_sample_fields(const tdstBlockResourceDisk *disk,
                                                       tdstBlockResourceMem *res,
                                                       unsigned long internal_base,
                                                       unsigned long external_base)
{
    res->Id = disk->Id;
    res->eType = disk->eType;
    res->unk_08 = disk->unk_14;
    res->uRes.stSample.bBalance = disk->bBalance;
    res->uRes.stSample.ulDataSize = disk->ulDataSize;
    res->uRes.stSample.unk_08 = disk->unk_20;
    res->uRes.stSample.unk_0c = disk->unk_24;
    res->uRes.stSample.owned = disk->owned;
    res->uRes.stSample.channels = disk->channels;
    res->uRes.stSample.external = disk->external;
    res->uRes.stSample.use_external = disk->use_external;
    res->uRes.stSample.unk_20 = disk->unk_30;
    if (disk->use_external) {
        res->uRes.stSample.payload_address = disk->external_offset + external_base;
        res->uRes.stSample.external_field = disk->external_field;
    } else {
        res->uRes.stSample.payload_address = disk->internal_offset + internal_base;
    }
}

/* decode_sound_sample: the same inside the tool lock, with the address and size of the data */
int __cdecl decode_sound_sample(const tdstBlockResourceDisk *disk, tdstBlockResourceMem *res,
                                unsigned long internal_base, unsigned long external_base)
{
    EnterCriticalSectionTool_();
    MouchardThreadTool(SNDMANAGER_CPP_FILE, 3357);
    res->uRes.stSample.sample_data = (void *)(disk->data_offset + external_base);
    res->uRes.stSample.buffer_size = disk->ulDataSize;
    decode_sample_fields(disk, res, internal_base, external_base);
    QuitCriticalSectionTool();
    return 1;
}

/* Unloads a resource's binary data and frees its buffers (sndmanager.cpp) */

/* release_sound_resource */
void __cdecl release_sound_resource(tdstBlockResourceMem *res)
{
    if (!res)
        return;
    EnterCriticalSectionTool_();
    MouchardThreadTool(SNDMANAGER_CPP_FILE, 3531);
    switch (res->eType) {
    case TYPE_SAMPLE:
        release_sample(res, 1);
        break;
    case TYPE_MULTITRACK:
        unload_resource_multitrack(res, 1);
        break;
    case TYPE_SILENCE:
        res->eType = TYPE_INVALID;
        break;
    }
    QuitCriticalSectionTool();
}

/* Unloads a resource's binary data, keeping its buffers (sndmanager.cpp) */

/* sound_release_binary_backend.
   guess: SndManager::UnloadResourceBinary of the sibling builds */
void __cdecl sound_release_binary_backend(tdstBlockResourceMem *res)
{
    if (res) {
        EnterCriticalSectionTool_();
        MouchardThreadTool(SNDMANAGER_CPP_FILE, 3560);
        switch (res->eType) {
        case TYPE_SAMPLE:
            unload_resource_sample(res, 0);
            break;
        case TYPE_MULTITRACK:
            unload_resource_multitrack(res, 0);
            break;
        case TYPE_SILENCE:
            res->eType = TYPE_INVALID;
            break;
        }
        QuitCriticalSectionTool();
    }
}

/* What a resource needs from the renderer to play (sndmanager.cpp) */

/* resource_requirement: the largest requirement of the resource or of its elements.
   guess: SndManager::GetNbHWVoice of the sibling builds */
unsigned long __cdecl resource_requirement(const tdstBlockResourceMem *res)
{
    unsigned long result;
    EnterCriticalSectionTool_();
    MouchardThreadTool(SNDMANAGER_CPP_FILE, 3051);
    result = 0;
    switch (res->eType) {
    case TYPE_SAMPLE:
    case TYPE_MULTITRACK:
    case 9:
        result = channel_requirement(locked_resource_channels(res));
        break;
    case 5: {
        int i;
        const tdstType5Element *element = res->uRes.stType5.elements;
        for (i = 0; i < res->uRes.stType5.count; ++i, ++element) {
            unsigned long requirement = resource_requirement(element->resource);
            if (result < requirement)
                result = requirement;
        }
        break;
    }
    default:
        QuitCriticalSectionTool();
        return 0;
    }
    QuitCriticalSectionTool();
    return result;
}
