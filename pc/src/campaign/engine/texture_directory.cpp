// texture_directory.cpp -- the directory of a file with the texels of textures
#include "texture_stream_views.h"
#include "../object/class.h"
#include "../object/object_iterator.h"

typedef TArray<UTexture *> TextureList;
typedef TArray<FName> NameList;

// UTextureStreamer::AddTexture: notes the texture under its name. The name of the function is invented.
INT UTextureStreamer::AddTexture(UTexture *Texture)
{
    Textures.Set(Texture->GetFName(), Texture);
    return 1;
}

// UTextureStreamer::AddTextures: notes all textures of a list. The name of the function is invented.
INT UTextureStreamer::AddTextures(TArray<UTexture *> &List)
{
    for (INT i = 0; i < List.Num(); i++) {
        UTexture *Texture = List(i);
        Textures.Set(Texture->GetFName(), Texture);
    }
    return 1;
}

// The value that stands for a texture of the file that is not loaded
#define NOT_LOADED ((UTexture *)0xdeadf00f)

// UTextureStreamer::CollectZoneTextures: finds the textures of all zones by their names. The name is invented.
void UTextureStreamer::CollectZoneTextures()
{
    ZoneTextures.Empty();
    for (INT Zone = 0; Zone < ZoneNames.Num(); Zone++) {
        TArray<FName> &Names = ZoneNames(Zone);
        TArray<UTexture *> List;
        for (INT i = 0; i < Names.Num(); i++) {
            FName Name = Names(i);
            UTexture *Texture = Textures.FindRef(Name);
            if (Texture && Texture != NOT_LOADED)
                List.AddItem(Texture);
        }
        INT Index = ZoneTextures.AddZeroed();
        ZoneTextures(Index) = List;
    }
}

// The iterator over all textures, as its callers use it. The name is invented.
void UseTextures()
{
    for (TObjectIterator<UTexture> It; It; ++It)
        It->AddToRoot();
}
// A list of lists of textures: a further list at the end, filled by assignment
template<> INT TArray<TextureList>::AddItem(const TextureList &Item)
{
    INT Index = AddZeroed();
    (*this)(Index) = Item;
    return Index;
}
// A list of lists of names: the same
template<> INT TArray<NameList>::AddItem(const NameList &Item)
{
    INT Index = AddZeroed();
    (*this)(Index) = Item;
    return Index;
}
// A list of lists of textures: a copy of all lists
template TArray<TextureList> &TArray<TextureList>::operator=(const TArray<TextureList> &);
// A list of lists of names: a copy of all lists
template TArray<NameList> &TArray<NameList>::operator=(const TArray<NameList> &);
// The map from names to textures: where the texture of a name stands
template UTexture **TMapBase<FName, UTexture *>::Find(const FName &);
template TMapBase<FName, UTexture *> &TMapBase<FName, UTexture *>::operator=(const TMapBase<FName, UTexture *> &);
template TMapBase<FName, FStreamEntry *> &TMapBase<FName, FStreamEntry *>::operator=(
    const TMapBase<FName, FStreamEntry *> &);

// The map from names to entries of the directory: a copy as a member of the derived map
template TMap<FName, FStreamEntry *> &TMap<FName, FStreamEntry *>::operator=(const TMap<FName, FStreamEntry *> &);
// The map from names to textures: a copy as a member of the derived map, and the texture of a name
template TMap<FName, UTexture *> &TMap<FName, UTexture *>::operator=(const TMap<FName, UTexture *> &);
template UTexture *TMap<FName, UTexture *>::FindRef(const FName &);
// The map from textures to the cube maps they are a face of
template UCubemap *&TMap<UTexture *, UCubemap *>::Set(UTexture *const &, UCubemap *const &);
template UCubemap *&TMapBase<UTexture *, UCubemap *>::Add(UTexture *const &, UCubemap *const &);
template UCubemap **TMapBase<UTexture *, UCubemap *>::Find(UTexture *const &);
// The map from textures to the properties that name them
template UProperty *&TMap<UTexture *, UProperty *>::Set(UTexture *const &, UProperty *const &);
template UProperty *&TMapBase<UTexture *, UProperty *>::Add(UTexture *const &, UProperty *const &);
// The entries of a directory: a copy of all
template TArray<FStreamEntry> &TArray<FStreamEntry>::operator=(const TArray<FStreamEntry> &);

// The maps of the streamer are made empty. The name is invented.
void UseMaps()
{
    FCubemapFaces Faces;
    TMapBase<UTexture *, UCubemap *> Base;
}

// A list of texts: a further text at the end, filled by assignment
template<> INT TArray<FString>::AddItem(const FString &Item)
{
    INT Index = AddZeroed();
    (*this)(Index) = Item;
    return Index;
}
// A list of directories: a further one at the end, filled by assignment
template<> INT TArray<FSharedDirectory>::AddItem(const FSharedDirectory &Item)
{
    INT Index = AddZeroed();
    (*this)(Index) = Item;
    return Index;
}
// The directories with all their members are copied by assignment. The name is invented.
void CopyDirectories(FStreamDirectory &A, UTextureStreamer &B, FSharedDirectory &C, FStreamEntry &D)
{
    A = *(const FStreamDirectory *)&B;
    B = *(const UTextureStreamer *)&C;
    C = *(const FSharedDirectory *)&A;
    D = *(const FStreamEntry *)&C;
}
