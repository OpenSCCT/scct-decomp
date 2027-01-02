// texture_streamer_names.cpp -- UTexStreamer: the names of the files that textures are streamed from, and their opening
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/platform_windows.h"
#include "../level/level.h"
#include "../object/class.h"
#include "../object/object_iterator.h"
#include "editor_globals.h"
#include "map_names.h"
#include "texture_stream_views.h"

// The name of a file without its folder (0x3d3070)
void appGetBaseFilename(const TCHAR *Filename, TCHAR *Dest, INT MaxLen);

// FindText: the position of SubStr in Text, or -1. The name is invented.
inline INT FindText(const FString &Text, const TCHAR *SubStr)
{
    const TCHAR *Found = appStrstr(*Text, SubStr);
    return Found ? Found - *Text : -1;
}

// UTexStreamer::StreamFileBaseName: the name of a stream file without folder and without "_tex.bin"; the name is
// invented
FString UTexStreamer::StreamFileBaseName(const TCHAR *Filename)
{
    TCHAR Buffer[64];
    appGetBaseFilename(Filename, Buffer, 64);
    FString Name(Buffer);
    INT Pos = FindText(Name, L"_tex.bin");
    if (Pos > -1)
        return Name.Left(Pos);
    return Name;
}

// UTexStreamer::GetStreamPath: where the stream file of a map, or of the level that is played, lies. The name is
// invented.
FString UTexStreamer::GetStreamPath(const TCHAR *MapName)
{
    FString Folder;
    FString Map(MapName ? MapName : L"");
    if (FindText(Map, L"_tex.bin") > -1)
        Map = StreamFileBaseName(MapName);
    FString Ending(L"_tex.bin");
    FString Path = Map.Num() ? RemoveMapExtension(Map) + L"\\"
                 : Level ? RemoveMapExtension(Level->GetOuter()->GetName()) + L"\\" : FString(L"");
    Folder = FString::Printf(L"..\\%sMaps\\", appDataFolder());
    if (Map.Num()) {
        if (Map(1) == ':')
            return RemoveMapExtension(Map) + Ending;
        return Folder + RemoveMapExtension(Map) + Ending;
    }
    if (Level)
        return Folder + RemoveMapExtension(Level->GetOuter()->GetName()) + Ending;
    return FString(L"");
}

// The texture of a name (0x1ad5f0). Retail calls it here; the compiler sees its body, so it knows that it keeps no
// address of the name.
template<> __declspec(noinline) UTexture **TMapBase<FName, UTexture *>::Find(const FName &Key)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == Key)
            return &Pairs(i).Value;
    return 0;
}
// The iterator over all textures (0x1adc70), called here as well
template<> __declspec(noinline) TObjectIterator<UTexture>::TObjectIterator() : FObjectIterator(UTexture::StaticClass()) {}

// UTexStreamer::Init: opens the stream files, makes the pool and finds out which textures are in the files
void UTexStreamer::Init()
{
    if (!GIsEditor && bNeedsInit) {
        bNeedsInit = 0;
        if (!GDeviceCanLoad) {
            if (GetTextureStreamerCall()->Version >= 4) {
                TArray<FString> &Files = GetTextureStreamerCall()->Files;
                for (INT i = 0; i < Files.Num(); i++) {
                    FString Path = GetStreamPath(*Files(i));
                    if (!Streamers->OpenFile(*Path))
                        appMsgf(0, L"Warning: Can't open stream file %s.", *Path);
                }
            } else {
                FString Path = GetStreamPath(0);
                if (!Streamers->OpenFile(*Path))
                    appMsgf(0, L"Warning: Can't open stream file %s.", *Path);
            }
        }
        Pack.Init((PoolSizeK + 100) * 1024, 0x80, 0, 1);
        for (TObjectIterator<UTexture> It; It; ++It) {
            UTexture *Texture = *It;
            TMap<FName, UTexture *> &Textures = GetTextureStreamer()->Textures;
            if (Textures.Find(Texture->GetFName())) {
                Textures.Set(Texture->GetFName(), Texture);
                Texture->bStreamable = 1;
                if (GSmallSplitScreenTextures && ((USplitScreenEngine *)Level->Engine)->IsSplitScreen())
                    ((UShrunkTexture *)Texture)->ShrinkTo(1);
            } else {
                Texture->bStreamable = 0;
            }
        }
        GetTextureStreamer()->CollectZoneTextures();
        FZoneSet AllZones = Level->CollectZones(ZONES_Visible | ZONES_AlwaysLoaded, -1, 0);
        Level->CollectTextures(Unwanted, AllZones, AllZones, 3);
        GetTextureStreamer()->VirtualSlot4();
    }
}
