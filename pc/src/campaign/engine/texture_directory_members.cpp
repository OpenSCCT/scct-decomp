// texture_directory_members.cpp -- the directory of a file with texels: its storage and its single object
#include "texture_directory_views.h"
#include "../core/array_archive.h"
#include "../render/vertex_streams.h"

// The value that stands for a texture of the file that is not loaded
#define NOT_LOADED ((UTexture *)0xdeadf00f)

// The functions of templates that retail calls here; their bodies may not be seen.
template<> void TArray<TCHAR>::Empty(INT Slack);                                                // 0x95e0
template<> void TArray<FTextureMap::TPair>::Empty(INT Slack);                                   // 0x7b8c0
template<> void TMapBase<FName, UTexture *>::Rehash();                                          // 0x762c0
template<> UTexture *&TMap<FName, UTexture *>::Set(const FName &InKey, UTexture *const &InValue);   // 0x7bac0

// Runs over the pairs of the map. The name is invented.
class FTextureMapIterator {
public:
    FTextureMapIterator(FTextureMap &InMap) : Map(InMap), Index(0) {}
    void operator++() { ++Index; }
    operator UBOOL() const { return Index < Map.Pairs.Num(); }
    FName &Key() { return Map.Pairs(Index).Key; }

private:
    FTextureMap &Map;
    INT          Index;
};

// UTextureStreamer::UTextureStreamer: an empty directory
UTextureStreamer::UTextureStreamer() {}

// FStreamDirectory::EmptyNames: gives the memory of the names back. The name of the function is invented.
void FStreamDirectory::EmptyNames()
{
    for (INT i = 0; i < Entries.Num(); i++) {
        FStreamEntry &Entry = Entries(i);
        Entry.Name.TArray<TCHAR>::Empty();
        Entry.FullName.TArray<TCHAR>::Empty();
    }
}

// UTextureStreamer::Serialize: the directory, then the names of the textures and the textures that each zone needs
void UTextureStreamer::Serialize(FArchive &Ar)
{
    FStreamDirectory::Serialize(Ar);
    if (Ar.IsLoading() || (Ar.IsSaving() && !GSaveCacheIds)) {
        Textures.Empty();
        for (INT i = 0; i < Entries.Num(); i++) {
            FStreamEntry &Entry = Entries(i);
            UTexture *Texture = NOT_LOADED;
            FName Name(*Entry.Name);
            Textures.Set(Name, Texture);
        }
    } else if (!Ar.IsSaving()) {
        for (FTextureMapIterator It(Textures); It; ++It)
            Ar << It.Key();
    }
    if (Ar.IsLoading())
        ZoneNames.Empty();
    if (Version > 5)
        Ar << ZoneNames;
}

// FindStreamEntry: what the stream files hold for a texture, 0 without an entry. The name is invented.
FStreamEntry *FindStreamEntry(UTexture *Texture)
{
    FName Name = Texture->GetFName();
    return GetTextureStreamer()->FindEntry(Name);
}
