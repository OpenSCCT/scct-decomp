// skeletal_small_arrays.cpp -- members of the arrays without capacity that an instance of a skeletal mesh keeps
#include "skeletal_mesh.h"
#include "compressed_quat.h"

// VIEW: part of TSArray, to be joined with core/containers.h. CountBytes follows that of TArray.
template<class T> class TCountedSArray : public TSArray<T> {
public:
    void CountBytes(FArchive &Ar) { Ar.CountBytes(ArrayNum * sizeof(T), ArrayNum * sizeof(T)); }
};

template void TCountedSArray<FName>::CountBytes(FArchive &);
template void TCountedSArray<UMeshAnimation *>::CountBytes(FArchive &);
template void TCountedSArray<FQuat>::CountBytes(FArchive &);
template void TCountedSArray<FCoords>::CountBytes(FArchive &);
template void TCountedSArray<FAnimChannel>::CountBytes(FArchive &);
template void TCountedSArray<FBoneScaler>::CountBytes(FArchive &);
template void TCountedSArray<FBoneControl>::CountBytes(FArchive &);
template void TCountedSArray<FIKBoneChain>::CountBytes(FArchive &);
template void TCountedSArray<FMirroredBones>::CountBytes(FArchive &);
template void TCountedSArray<FCompressedQuat48>::CountBytes(FArchive &);
template INT TSArray<UMeshAnimation *>::Add(INT);
template INT TSArray<FQuat>::Add(INT);
template INT TSArray<FCoords>::Add(INT);
template INT TSArray<FAnimChannel>::Add(INT);
template INT TSArray<FBoneScaler>::Add(INT);
template INT TSArray<FIKBoneChain>::Add(INT);
template INT TSArray<FTagAnim>::Add(INT);
template INT TSArray<FMirroredBones>::Add(INT);
template INT TSArray<FCompressedQuat48>::Add(INT);
template FBoneControl &TSArray<FBoneControl>::operator()(INT);
template FCoords &TSArray<FCoords>::operator()(INT);
template const FCoords &TSArray<FCoords>::operator()(INT) const;
template void TSArray<FCompressedQuat48>::Remove(INT, INT);
template void TSArray<FAnimChannel>::Remove(INT, INT);
template void TSArray<FBoneScaler>::Remove(INT, INT);
template void TSArray<FBoneControl>::Remove(INT, INT);
template void TSArray<FTagAnim>::Remove(INT, INT);
template void *operator new(unsigned int, TSArray<FMirroredBones> &);
template void *operator new(unsigned int, TSArray<FCompressedQuat48> &);
template void *operator new(unsigned int, TSArray<FCoords> &);
template void *operator new(unsigned int, TSArray<FName> &);
template void *operator new(unsigned int, TSArray<UMeshAnimation *> &);
template void *operator new(unsigned int, TSArray<FQuat> &);
template void *operator new(unsigned int, TSArray<FAnimChannel> &);
template void *operator new(unsigned int, TSArray<FBoneScaler> &);
template void *operator new(unsigned int, TSArray<FBoneControl> &);
template void *operator new(unsigned int, TSArray<FIKBoneChain> &);
template FBoneControl &TArray<FBoneControl>::operator()(INT);
template FCoords &TArray<FCoords>::operator()(INT);
template const FCoords &TArray<FCoords>::operator()(INT) const;
template void TArray<FAnimSequence>::CountBytes(FArchive &);

// An element of 0x48 bytes of a mesh's array. The name is invented.
struct FBytes72 { INT unk_0[18]; };
struct FBytes136 { INT unk_0[34]; };
struct FVectorPair { FLOAT unk_0[12]; };
template void TArray<FBytes72>::CountBytes(FArchive &);
template FBytes136 &TArray<FBytes136>::operator()(INT);
template FVectorPair &TArray<FVectorPair>::operator()(INT);
