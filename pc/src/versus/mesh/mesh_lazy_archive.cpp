// mesh_lazy_archive.cpp -- archive serialization of skeletal-mesh lazy arrays
#include "../build.h"
#include "../core/containers.h"
#include "../core/lazy_archive.h"

struct FSkeletalVertexInfluence;
struct FMeshFace;
FArchive& operator<<(FArchive& Ar, TArray<FSkeletalVertexInfluence>& Array);
FArchive& operator<<(FArchive& Ar, TArray<FMeshFace>& Array);
FArchive& SerializeIndex(FArchive& Ar, INT& Value);

// operator<< forwards compact indices to their period implementation.
inline FArchive& operator<<(FArchive& Ar, FCompactIndex& Index) {
    return SerializeIndex(Ar, Index.Value);
}

// Scaffolding for the link: a level of detail saves its influences.
FArchive& SerializeMeshInfluences(FArchive& Ar, TLazyArray<FSkeletalVertexInfluence>& Influences) {
    return Ar << Influences;
}

// Scaffolding for the link: a level of detail saves its faces.
FArchive& SerializeMeshFaces(FArchive& Ar, TLazyArray<FMeshFace>& Faces) {
    return Ar << Faces;
}
