// mesh_stream_saving.cpp -- the construction of the static mesh streamer
#include "mesh_stream_views.h"

// UMeshStreamer::UMeshStreamer: an idle streamer. The rest of the members gets its values from Setup.
UMeshStreamer::UMeshStreamer()
{
    Setup(0);
}
