// mesh_stream_views.h -- the object that loads the vertices of static meshes while the game runs, and its files
//
// The script class Engine.SMStreamer is the object that decides what is loaded. The allocations of a second class, the
// directory of a file with vertices, carry the tag "USMStreamer". Names without evidence are invented.
#ifndef CAMPAIGN_STATIC_MESH_MESH_STREAM_VIEWS_H
#define CAMPAIGN_STATIC_MESH_MESH_STREAM_VIEWS_H

#include "../core/containers.h"
#include "../object/object.h"

class AActor;
class ULevel;
class UStaticMesh;
class UViewport;

// VIEW: Engine.SMStreamer, to be joined with engine/streamer.h
class UMeshStreamer : public UObject {
public:
    FString GetStreamFile(const TCHAR *MapName);            // 0x1c7240
    FString GetStreamPath(const TCHAR *MapName);            // 0x1c7480

    TArray<UStaticMesh *> Loaded;           // 0x28
    TArray<UStaticMesh *> Unwanted;         // 0x34
    TArray<UStaticMesh *> Wanted;           // 0x40
    BYTE                  unk_4c[0xb8 - 0x4c];
    ULevel               *Level;            // 0xb8
};

// The name of a stream file without folder and without "_sm.bin".
FString StreamFileBaseName(const TCHAR *Filename);          // 0x1c6e10

// The name of a file without folder and extension, at most MaxLen characters. The name is invented.
void appGetBaseFilename(const TCHAR *Filename, TCHAR *Dest, INT MaxLen);    // 0x3d3070

#endif // CAMPAIGN_STATIC_MESH_MESH_STREAM_VIEWS_H
