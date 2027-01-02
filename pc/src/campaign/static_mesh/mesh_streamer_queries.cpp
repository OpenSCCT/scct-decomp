// mesh_streamer_queries.cpp -- small functions of the static mesh streamer and of its map of names
#include "../core/app_text.h"
#include "../core/map_template.h"
#include "mesh_stream_views.h"

// VIEW: part of UMeshStreamer, to be joined with mesh_stream_views.h. The name is invented.
class UMeshStreamerCommands : public UMeshStreamer {
public:
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);                    // 0x1c6000
};

// UMeshStreamerCommands::Exec: DLFREEMEM gives the memory for vertices back. The name of the function is that of all
// functions for console commands.
UBOOL UMeshStreamerCommands::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    const TCHAR *Str = Cmd;
    UBOOL bResult = 1;
    if (ParseCommand(&Str, L"DLFREEMEM"))
        Pack.Exit(1);
    else
        bResult = 0;
    return bResult;
}

// UMeshStreamer::AddVisibleZones: notes which zones are seen from a list of zones. The zones whose meshes are always
// loaded are found once. The name is invented.
void UMeshStreamer::AddVisibleZones(TArray<INT> &List)
{
    unk_7c = FZoneSet();
    for (INT i = 0; i < List.Num(); i++)
        unk_7c |= Level->Model->Zones[List(i)].Visibility;
    if (!unk_b4) {
        unk_a4 = FZoneSet();
        for (INT i = 1; i < Level->Model->NumZones; i++) {
            AZoneInfo *Info = (AZoneInfo *)Level->Model->Zones[i].ZoneActor;
            if (Info && Info->alwaysLoaded)
                unk_a4.Set(i);
        }
        unk_b4 = 1;
    }
    unk_7c |= unk_a4;
}

// The map from names to meshes
template UStaticMesh **TMapBase<FName, UStaticMesh *>::Find(const FName &);
template UStaticMesh *TMap<FName, UStaticMesh *>::FindRef(const FName &);
