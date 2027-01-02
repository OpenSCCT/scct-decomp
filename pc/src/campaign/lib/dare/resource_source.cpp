// resource_source.cpp -- makes the source that fits the type of a resource

#include "multitrack_source.h"
#include "sample_source.h"
#include "silence_source.h"

// CreateResourceSource: makes the source of a resource
int CreateResourceSource(ResourceSource **source, const SourceData *data, MixFormat *format,
                         tdstBlockResourceMem *resource, const VoiceParam *param)
{
    switch (resource->eType) {
    case TYPE_SAMPLE:
        return CreateSampleSource(source, data, format, resource, param);
    case TYPE_MULTITRACK:
        return CreateMultiTrackSource(source, data, format, resource, param);
    case TYPE_SILENCE:
        return CreateSilenceSource(source, format, resource, param);
    }
    return -1;
}

// DestroyResourceSource: every source knows the function that frees it
void DestroyResourceSource(ResourceSource **source)
{
    (*source)->destroy(source);
}
