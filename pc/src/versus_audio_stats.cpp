// versus_audio_stats.cpp -- registration of the audio statistics of the Versus executable
#include "versus_build.h"
#include "versus_audio_stats.h"

// FAudioStats::Init
// Registers the audio statistics with GStats once; later callers copy the registered indices.
void FAudioStats::Init()
{
    if (GStats.Registered[STATSTYPE_Audio]) {
        INT *next = &unk_4;
        for (INT i = 0; i < GStats.Stats[STATSTYPE_Audio].Num(); ++i)
            *next++ = GStats.Stats[STATSTYPE_Audio](i).Index;
        return;
    }
    unk_10 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"PlaySound", L"Audio",
                                  STATSUNIT_Combined_Default_MSec);
    unk_4 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"PlaySound", L"Audio",
                                 STATSUNIT_MSec);
    unk_14 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"Occlusion", L"Audio",
                                  STATSUNIT_Combined_Default_MSec);
    unk_c = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"Occlusion", L"Audio",
                                 STATSUNIT_MSec);
    unk_8 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"Update", L"Audio",
                                 STATSUNIT_MSec);
    unk_18 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"Streaming", L"Audio",
                                  STATSUNIT_Default);
    unk_1c = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"Streaming HD",
                                  L"Audio", STATSUNIT_Default);
    unk_20 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"Regular", L"Audio",
                                  STATSUNIT_Default);
    unk_24 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"StoppedSounds",
                                  L"Audio", STATSUNIT_Default);
    unk_28 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"CurrentMusicId",
                                  L"Audio", STATSUNIT_Default);
    unk_2c = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"KB Data", L"Audio",
                                  STATSUNIT_Default);
    unk_30 = GStats.RegisterStats(STATSTYPE_Audio, STATSDATATYPE_Integer, L"KB Static Buffers",
                                  L"Audio", STATSUNIT_Default);
    GStats.Registered[STATSTYPE_Audio] = 1;
}
