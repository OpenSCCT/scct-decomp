// versus_uniaudio_playback.cpp -- stopping sounds and music, and releasing sounds
#include "versus_uniaudio_playback.h"

// UUNIAudioSubsystem::UnregisterSound
void UUNIAudioSubsystem::UnregisterSound(USound *Sound)
{
    if ((Sound->Flags & SOUND_AtRandom) || (Sound->Flags & SOUND_BySurface)
        || (Sound->Flags & SOUND_Sequence)) {
        Sound->Handle = 0;
    } else {
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).Sound == Sound)
                StopSource(i);
        }
        if (Sound->Handle)
            Device.UnloadSound(Sound);
    }
}

// UUNIAudioSubsystem::StopSound
UBOOL UUNIAudioSubsystem::StopSound(AActor *Actor, USound *Sound)
{
    UBOOL bStopped = 0;
    if (!Actor && !Sound) {
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (!(Device.Sources(i).Flags & SOURCE_Music))
                StopSource(i);
        }
        Device.CloseUnusedStreams();
        return 1;
    }
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Sound) {
            if (Actor) {
                if (Actor == Device.Sources(i).Actor && Sound == Device.Sources(i).Sound) {
                    StopSource(i);
                    bStopped = 1;
                }
            } else if (Sound == Device.Sources(i).Sound) {
                StopSource(i);
                bStopped = 1;
            }
        } else if (Actor && Actor == Device.Sources(i).Actor) {
            StopSource(i);
            bStopped = 1;
        }
    }
    return bStopped;
}

// UUNIAudioSubsystem::NoteDestroy
void UUNIAudioSubsystem::NoteDestroy(AActor *Actor)
{
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).Actor == Actor) {
            if ((Device.Sources(i).SlotId & 0xe) == 8)
                StopSource(i);
            else
                Device.Sources(i).Actor = 0;
        }
        if (Device.Sources(i).Sequence)
            Device.Sources(i).Sequence->Actor = 0;
    }
}

// UUNIAudioSubsystem::PlayMusic
INT UUNIAudioSubsystem::PlayMusic(USound *Song, FLOAT FadeInTime)
{
    if (MusicSource && Device.Sources(MusicSource - 1).Sound == Song
        && Device.Sources(MusicSource - 1).State != SOURCEFADE_Out)
        return MusicSource;
    INT NewSource = 0;
    if (Song) {
        if ((Song->Flags & SOUND_AtRandom) || (Song->Flags & SOUND_BySurface)
            || (Song->Flags & SOUND_Sequence))
            return 0;
        FLOAT Volume = MusicVolume;
        if (Volume <= MIN_VOLUME) {
            CurrentMusic = Song;
            return 0;
        }
        if (MusicSource && Device.Sources(MusicSource - 1).Sound && !(Song->Flags & SOURCE_Loop)
            && (Device.Sources(MusicSource - 1).Sound->Flags & SOURCE_Loop))
            CurrentMusic = Device.Sources(MusicSource - 1).Sound;
        else
            CurrentMusic = 0;
        PlaySound(0, 1, Song, GMath_Zero, Volume, 1000.f, 1.f,
                  SOURCE_Music | SOURCE_Unpositioned, FadeInTime, 0.f, -1);
        for (INT i = 0; i < Device.Sources.Num(); i++) {
            if (Device.Sources(i).Sound == Song) {
                NewSource = i + 1;
                break;
            }
        }
    } else {
        CurrentMusic = 0;
    }
    if (MusicSource)
        StopMusic(0, MusicSource, FadeInTime >= 2.f ? FadeInTime : 2.f);
    MusicSource = NewSource;
    return MusicSource;
}

// UUNIAudioSubsystem::StopMusic
UBOOL UUNIAudioSubsystem::StopMusic(USound *Song, INT SongHandle, FLOAT FadeOutTime)
{
    if (Song && MusicSource && Song == Device.Sources(MusicSource - 1).Sound)
        SongHandle = MusicSource;
    SongHandle--;
    if (SongHandle < Device.Sources.Num() && SongHandle >= 0 && Device.Sources(SongHandle).Sound) {
        if (FadeOutTime > 0.f) {
            Device.Sources(SongHandle).FadeElapsed = 0.f;
            Device.Sources(SongHandle).FadeTime = FadeOutTime;
            Device.Sources(SongHandle).State = SOURCEFADE_Out;
        } else {
            StopSource(SongHandle);
        }
        if (MusicSource == SongHandle + 1)
            MusicSource = 0;
        return 1;
    }
    return 0;
}

// UUNIAudioSubsystem::StopAllMusic
INT UUNIAudioSubsystem::StopAllMusic(FLOAT FadeOutTime)
{
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        if (Device.Sources(i).Flags & SOURCE_Music)
            StopMusic(0, i + 1, FadeOutTime);
    }
    MusicSource = 0;
    return 0;
}

// UUNIAudioSubsystem::SetZoom
void UUNIAudioSubsystem::SetZoom(FLOAT InZoom)
{
    Zoom = InZoom;
    UpdateRadius(0);
}

// UUNIAudioSubsystem::VirtualSlot15, called when the program stops on an error
void UUNIAudioSubsystem::VirtualSlot15()
{
    if (GVoiceEngine) {
        GVoiceEngine = 0;
        Device.Shutdown();
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
void Driver_Playback(UUNIAudioSubsystem *Audio, USound *Sound, AActor *Actor)
{
    Escape(&GMalloc);
    Audio->UUNIAudioSubsystem::UnregisterSound(Sound);
    Audio->UUNIAudioSubsystem::StopSound(Actor, Sound);
    Audio->UUNIAudioSubsystem::NoteDestroy(Actor);
    Audio->UUNIAudioSubsystem::PlayMusic(Sound, 1.f);
    Audio->UUNIAudioSubsystem::StopMusic(Sound, 1, 1.f);
    Audio->UUNIAudioSubsystem::StopAllMusic(1.f);
    Audio->UUNIAudioSubsystem::SetZoom(1.f);
    Audio->UUNIAudioSubsystem::VirtualSlot15();
}
