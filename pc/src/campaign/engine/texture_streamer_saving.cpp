// texture_streamer_saving.cpp -- UTexStreamer: the writing of the file that the textures of a level
// are streamed from
//
// The file that the same class of static meshes has is static_mesh/mesh_stream_names.cpp; both work
// alike.
#include "../core/compiled_out_check.h"
#include "../core/file_manager.h"
#include "../core/platform_windows.h"
#include "../object/class.h"
#include "texture_stream_views.h"
// The original had UTexStreamer::GetStreamPath in this file: the compiler must see its body to know
// that it keeps no pointer to the text that it returns. Both files are to be joined.
#include "texture_streamer_names.cpp"


extern UBOOL GIsEditor;

// VIEW: part of FStreamDirectory, to be joined with stream_directory.h. The names are invented.
class FNamedDirectory : public FStreamDirectory {
public:
    FStreamEntry *Find(const TCHAR *Name);                                  // 0x1ac240
};
inline FStreamEntry *FindByName(FStreamDirectory *Directory, const TCHAR *Name)
{
    return ((FNamedDirectory *)Directory)->Find(Name);
}

// UTextureStreamer::AddTextures: notes all textures of a list. The name of the function is
// invented.
inline INT UTextureStreamer::AddTextures(TArray<UTexture *> &List)
{
    for (INT i = 0; i < List.Num(); i++) {
        UTexture *Texture = List(i);
        Textures.Set(Texture->GetFName(), Texture);
    }
    return 1;
}

// AddFile: adds a file to a list. A cleared element is filled by assignment. The name is invented.
inline INT AddFile(TArray<FString> &Files, const FString &File)
{
    INT Index = Files.AddZeroed();
    Files(Index) = File;
    return Index;
}

// Another stream file that this one shares textures with: 0x70 bytes. The names are invented.
struct FSharedStream {
    UTextureStreamer Directory;
    FString          File;          // 0x64
};

// A list of shared files: a further one at the end, filled by assignment
template<> inline INT TArray<FSharedStream>::AddItem(const FSharedStream &Item)
{
    INT Index = AddZeroed();
    (*this)(Index) = Item;
    return Index;
}

// WriteMips: writes the texels of all sizes of a texture, or of all but the largest. The name is
// invented.
static void WriteMips(UTexture *Texture, FArchive &Ar, UBOOL bWithoutLargest)
{
    INT i = 0;
    if (bWithoutLargest && Texture->Mips.Num() > 1)
        i = 1;
    for (; i < Texture->Mips.Num(); i++)
        Ar.Serialize(Texture->Mips(i).DataArray.Data, Texture->Mips(i).DataArray.ArrayNum);
}

// FindFace: the cube map that a texture is a face of, or null. The name is invented.
// FAKEMATCH: the original is most likely Faces.Find(Texture) of core/map_template.h. Retail has its
// instructions in other registers; the mask in a statement of its own gives those.
inline UCubemap **FindFace(FCubemapFaces &Faces, UTexture *const &Texture)
{
    INT Slot = Faces.HashCount - 1;
    Slot &= GetTypeHash(Texture);
    for (INT i = Faces.Hash[Slot]; i != -1; i = Faces.Pairs(i).HashNext)
        if (Faces.Pairs(i).Key == Texture)
            return &Faces.Pairs(i).Value;
    return 0;
}

// UTexStreamer::SaveStreamFile: writes the texels of all textures of the level that are not in a
// shared file, and the directory. Each texture is written a second time without its largest size.
// The name is invented.
void UTexStreamer::SaveStreamFile(const TCHAR *MapName)
{
    FString Path = GetStreamPath(MapName);
    if (GTextureStreamers) {
        GTextureStreamers->Close();
        GTextureStreamers = 0;
    }
    FArchive *Ar = GFileManager->CreateFileWriter(*Path, FILEWRITE_EvenIfReadOnly, GNull);
    check(Ar);
    if (Ar) {
        TArray<UTexture *> Textures;
        GetTextureStreamer()->Reset();
        CollectStreamed(Textures);
        TArray<FSharedStream> Shared;
        for (INT i = 0; i < SharedFiles.Num(); i++) {
            if (SharedFiles(i).Num()) {
                FSharedStream Stream;
                FString File = GetStreamPath(*SharedFiles(i));
                FArchive *Reader = GFileManager->CreateFileReader(*File, 0, GNull);
                if (Reader) {
                    Stream.File = SharedFiles(i);
                    Stream.Directory.VirtualSlot2(*Reader, 1, 0);
                    delete Reader;
                    Shared.AddItem(Stream);
                } else {
                    appMsgf(0, L"Can't find/share stream file specified: %s", *File);
                }
            }
        }
        FCubemapFaces Faces;
        {
            TArray<UCubemap *> Cubemaps;
            for (INT iTexture = 0; iTexture < Textures.Num(); iTexture++)
                if (Textures(iTexture)->IsA(UCubemap::StaticClass()))
                    Cubemaps.AddItem((UCubemap *)Textures(iTexture));
            for (INT i = 0; i < Textures.Num(); i++) {
                UTexture *Texture = Textures(i);
                for (INT iCubemap = 0; iCubemap < Cubemaps.Num(); iCubemap++) {
                    UCubemap *Cubemap = Cubemaps(iCubemap);
                    for (INT iFace = 0; iFace < 6; iFace++)
                        if (Cubemap->Faces[iFace] == Texture)
                            Faces.Set(Texture, Cubemap);
                }
            }
        }
        TArray<FStreamEntry> &Entries = GetTextureStreamer()->Entries;
        Entries.Empty();
        Entries.AddZeroed(Textures.ArrayNum);
        for (INT Pass = 0; Pass < 2; Pass++) {
            UBOOL bWithoutLargest = Pass == 1;
            for (INT iTexture = 0; iTexture < Textures.Num(); iTexture++) {
                UTexture *Texture = Textures(iTexture);
                UBOOL bRGBA8 = 0;
                if (!bWithoutLargest) {
                    FStreamEntry *Same = FindByName(GetTextureStreamer(), NameText(Texture));
                    if (Same)
                        appMsgf(0, L"Error: Different textures with same name. This will prevent "
                                   L"texture streaming to work properly. (%s, %s)",
                                Texture->GetFullName(), Same->FullName);
                }
                FStreamEntry &Entry = Entries(iTexture);
                FStreamEntry *Found = 0;
                INT iShared;
                for (iShared = 0; iShared < Shared.Num(); iShared++) {
                    Found = FindByName(&Shared(iShared).Directory, NameText(Texture));
                    if (!bWithoutLargest && Found && Found->SaveCount != Texture->TexVerNumber) {
                        appMsgf(0, L"Error: The texture %s is not synched with %s currently as a "
                                   L"sharable stream file. Make sure you have retail versions of "
                                   L"the pkgs you want to share.",
                                Texture->GetFullName(), GetStreamPath(*Shared(iShared).File));
                        Found = 0;
                    } else if (Found) {
                        break;
                    }
                }
                if (Found) {
                    Entry = *Found;
                    Entry.File = iShared + 1;
                } else {
                    Entry.Name = NameText(Texture);
                    Entry.FullName = Texture->GetFullName();
                    Entry.SaveCount = Texture->TexVerNumber;
                    if (!bWithoutLargest) {
                        Entry.Offset = Ar->Tell();
                        Entry.unk_28 = Entry.unk_30 = -1;
                    } else {
                        Entry.unk_2c = Ar->Tell();
                        Entry.unk_30 = -1;
                    }
                    if (Texture->IsA(UCubemap::StaticClass())) {
                        UCubemap *Cubemap = (UCubemap *)Texture;
                        for (INT iFace = 0; iFace < 6; iFace++) {
                            UTexture *Face = Cubemap->Faces[iFace];
                            if (Face) {
                                Face->LoadMips();
                                INT USize = 0;
                                INT VSize = 0;
                                for (INT i = 0; i < Face->Mips.Num(); i++) {
                                    FMipmap &Mip = Face->Mips(i);
                                    // A size that is missing in between: only the largest one is
                                    // used.
                                    if (i > 0 && (Mip.USize < USize / 2 || Mip.VSize < VSize / 2)) {
                                        if (Face->Mips.Num() > 1)
                                            Face->Mips.Remove(1, Face->Mips.Num() - 1);
                                        break;
                                    }
                                    USize = Mip.USize;
                                    VSize = Mip.VSize;
                                }
                                WriteMips(Face, *Ar, bWithoutLargest);
                                if (iFace < 5) {
                                    INT Pos = (Ar->Tell() + 127) & ~127;
                                    Ar->Seek(Pos);
                                }
                                if (!GIsEditor && bWithoutLargest)
                                    Face->UnloadMips();
                                bRGBA8 |= Face->Format == TEXF_RGBA8;
                            }
                        }
                    } else if (FindFace(Faces, Texture)) {
                        continue;
                    } else {
                        Texture->LoadMips();
                        WriteMips(Texture, *Ar, bWithoutLargest);
                        if (!GIsEditor && bWithoutLargest)
                            Texture->UnloadMips();
                        bRGBA8 = Texture->Format == TEXF_RGBA8;
                    }
                    INT End = (Ar->Tell() + 511) & ~511;
                    Ar->Seek(End);
                    if (!bWithoutLargest)
                        Entry.Size = End - Entry.Offset;
                    else
                        Entry.unk_34 = End - Entry.unk_2c;
                    if (bRGBA8) {
                        if (!bWithoutLargest)
                            Entry.unk_28 = Ar->Tell();
                        else
                            Entry.unk_30 = Ar->Tell();
                    }
                }
            }
        }
        GetTextureStreamer()->BuildMap();
        TCHAR BaseName[64];
        appGetBaseFilename(*Path, BaseName, 64);
        GetTextureStreamer()->Files.Empty();
        {
            FString ThisFile(BaseName);
            AddFile(GetTextureStreamer()->Files, ThisFile);
        }
        for (INT iFile = 0; iFile < SharedFiles.Num(); iFile++) {
            if (SharedFiles(iFile).Num())
                AddFile(GetTextureStreamer()->Files, SharedFiles(iFile));
        }
        GetTextureStreamer()->VirtualSlot2(*Ar, 1, 0);
        GetTextureStreamer()->AddTextures(Textures);
        Ar->Close();
        delete Ar;
    }
}
