// mesh_stream_maps.cpp -- functions of the hash maps that the static mesh streamer uses
#include "../core/map_template.h"
#include "../mesh/static_mesh.h"

class UStaticMesh;
class UProperty;

typedef TArray<UStaticMesh *> MeshList;

// The map from meshes to the properties that name them, filled by the search for streamed meshes (0x1c8070)
template UProperty *&TMapBase<UStaticMesh *, UProperty *>::Add(UStaticMesh *const &, UProperty *const &);
// The same map: changes the value of a mesh, or adds the pair
template UProperty *&TMap<UStaticMesh *, UProperty *>::Set(UStaticMesh *const &, UProperty *const &);

// The map from names to meshes of a stream file: a copy of all pairs, and a new table of first pairs
template TMapBase<FName, UStaticMesh *> &TMapBase<FName, UStaticMesh *>::operator=(
    const TMapBase<FName, UStaticMesh *> &);
// The same copy as a member of the derived map
template TMap<FName, UStaticMesh *> &TMap<FName, UStaticMesh *>::operator=(const TMap<FName, UStaticMesh *> &);
