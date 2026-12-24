// theme_voice.cpp -- plays the parts of themes one after the other and changes from one theme to the next

#include "theme.h"

extern tdstBlockResourceMem *GNoResource;

// ThemeVoice::operator new
void *ThemeVoice::operator new(size_t size)
{
    return SND_fn_pvMallocSnd(size);
}

// ThemeVoice::operator delete
void ThemeVoice::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// ThemeVoice::GetCurrent
Theme *ThemeVoice::GetCurrent()
{
    return current;
}

// ThemeVoice::GetNext: the theme that follows the current one
Theme *ThemeVoice::GetNext()
{
    return next;
}

// ThemeVoice::GetNextPart: finds the part to play after the last one
ThemePart *ThemeVoice::GetNextPart(int *source)
{
    ThemePart *found;

    if (state == THEME_VOICE_ENDED) {
        return 0;
    }
    if (next) {
        long time;
        if (next->GetStart() == LAST_INDEX) {
            if (current->GetLinkMode() == 3) {
                found = next->GetPartAt(current->GetIndex() + 1, &time);
                next_time += time;
                *source = NEXT_SAME_INDEX;
            } else if (current->GetTransition() && part != current->GetTransition()) {
                found = current->GetTransition();
                *source = NEXT_TRANSITION;
            } else {
                found = next->GetFirstPart();
                *source = NEXT_THEME_START;
            }
        } else {
            found = next->GetPartAt(next->GetStart(), &time);
            next_time += time;
            if (current->GetLinkMode() == 3) {
                *source = NEXT_SAME_INDEX;
            } else if (current->GetTransition() && part != current->GetTransition()) {
                *source = NEXT_TRANSITION;
            } else {
                *source = NEXT_THEME_START;
            }
        }
    } else if (!part) {
        found = current->GetFirstPart();
        *source = NEXT_SAME_THEME;
    } else {
        found = current->GetPartAfter(part);
        if (!found) {
            found = current->GetTransition();
            *source = found ? NEXT_TRANSITION : NEXT_END;
        }
        *source = NEXT_SAME_THEME;
    }
    return found;
}

// ThemeVoice::FadeIn: raises the tracks that the new theme plays
void ThemeVoice::FadeIn()
{
    if ((*part->GetResource())->eType == TYPE_MULTITRACK_PART) {
        unsigned long track_bit = 1;
        unsigned long track_count = ((const MultiTrackPart *)*part->GetResource())->track_count;
        for (unsigned long i = 0; i < track_count; i++) {
            if ((*current->GetResource())->track_mask & track_bit) {
                FadeTrack(0, (*current->GetResource())->fade_in_time, (*current->GetResource())->fade_out_shape, i,
                          ((const MultiTrackPart *)*part->GetResource())->stream);
            } else {
                FadeTrack(0, 0, (*current->GetResource())->fade_out_shape, i,
                          ((const MultiTrackPart *)*part->GetResource())->stream);
            }
            track_bit <<= 1;
        }
        faded = 0;
    }
}

// ThemeVoice::GetTime: the time a theme has played
long ThemeVoice::GetTime(Theme *theme)
{
    if (theme == playing) {
        if (voice == NO_VOICE) {
            return NO_TIME;
        }
        long part_time = GetTransitionTime(voice);
        return part_time + theme->GetTime();
    }
    return theme->GetTime();
}

// ThemeVoice::Pause: pauses the voice of the renderer
void ThemeVoice::Pause()
{
    if (voice != NO_VOICE) {
        PauseTransition(voice);
    }
}

// ThemeVoice::Resume: lets the voice of the renderer go on
void ThemeVoice::Resume()
{
    if (voice != NO_VOICE) {
        ResumeTransition(voice);
    }
}

// ThemeVoice::CheckFadeOut: lowers the tracks that the next theme does not play when little time is left
void ThemeVoice::CheckFadeOut()
{
    if (fade_pending && !no_fade) {
        long time_left = GetResourceLength(*part->GetResource()) - GetTransitionTime(voice);
        if (time_left <= (*current->GetResource())->fade_out_time) {
            unsigned long track_bit = 1;
            unsigned long track_count = ((const MultiTrackPart *)*part->GetResource())->track_count;
            for (unsigned long i = 0; i < track_count; i++) {
                if ((*current->GetResource())->track_mask & track_bit) {
                    FadeTrack(SILENCE_VOLUME, time_left, (*current->GetResource())->fade_out_shape, i,
                              ((const MultiTrackPart *)*part->GetResource())->stream);
                    faded = 1;
                }
                track_bit <<= 1;
            }
            fade_pending = 0;
            faded = 1;
        }
    }
}

// ThemeVoice::GetLink: the number that lets a new theme follow this one
long ThemeVoice::GetLink()
{
    return link;
}

// ThemeVoice::GetState
int ThemeVoice::GetState()
{
    return state;
}

// ThemeVoice::FadeOut: lowers the tracks that the next theme does not play, now or later
void ThemeVoice::FadeOut()
{
    if ((*part->GetResource())->eType == TYPE_MULTITRACK_PART) {
        unsigned long track_bit = 1;
        unsigned long track_count = ((const MultiTrackPart *)*part->GetResource())->track_count;
        Theme *theme = current;
        if ((*theme->GetResource())->fade_at_once) {
            for (unsigned long i = 0; i < track_count; i++) {
                if ((*current->GetResource())->track_mask & track_bit) {
                    FadeTrack(SILENCE_VOLUME, (*current->GetResource())->fade_out_time, (*current->GetResource())->fade_out_shape, i,
                              ((const MultiTrackPart *)*part->GetResource())->stream);
                    faded = 1;
                }
                track_bit <<= 1;
            }
        } else {
            long time_left = GetResourceLength(*part->GetResource()) - GetTransitionTime(voice);
            if (time_left > (*current->GetResource())->fade_out_time) {
                fade_pending = 1;
            } else if (steps.GetCount() > 0) {
                fade_pending = 1;
                no_fade = 1;
            } else {
                for (unsigned long i = 0; i < track_count; i++) {
                    if ((*current->GetResource())->track_mask & track_bit) {
                        FadeTrack(SILENCE_VOLUME, time_left, (*current->GetResource())->fade_out_shape, i,
                                  ((const MultiTrackPart *)*part->GetResource())->stream);
                        faded = 1;
                    }
                    track_bit <<= 1;
                }
            }
        }
    }
}

// ThemeVoice::IsEmpty: whether no theme is left
int ThemeVoice::IsEmpty()
{
    if (!current && !next && !finished.GetCount()) {
        return 1;
    }
    return 0;
}

// ThemeVoice::PartEnded: the renderer has finished a part; its theme or the next one goes on
void ThemeVoice::PartEnded()
{
    if (steps.GetCount()) {
        ThemeStep ended = SoundList<ThemeStep>::GetAt(steps.GetLast());
        ended.theme->PartEnded(ended.part);
        SoundList<ThemeStep>::Node *position = steps.GetLast()->previous;
        if (position && position->value.theme != ended.theme) {
            if (faded) {
                FadeIn();
            }
            ended.theme->End();
            playing = position->value.theme;
            playing->SetActive(1);
            if (next_time) {
                playing->SetTime(next_time);
                next_time = 0;
            }
        }
        steps.RemoveLast();
    }
}

// ThemeVoice::SetTheme: takes the theme as the current or the next one
void ThemeVoice::SetTheme(Theme *theme, const VoiceParam *param)
{
    if (!current) {
        current = theme;
        theme->SetStart(param->unk_ac[11]);
        return;
    }
    if (next) {
        finished.AddLast(next);
    }
    next = theme;
    if ((*current->GetResource())->link_mode == 3) {
        FadeOut();
    }
    next->SetStart(param->unk_ac[11]);
}

// ThemeVoice::Start: plays the first two parts
long ThemeVoice::Start(const VoiceParam *param, void *owner, long priority)
{
    long time;
    ThemePart *first;
    VoiceParam theme_param;
    tdstBlockResourceMem *no_resource;

    if (current->GetStart() != LAST_INDEX) {
        Theme *start_theme = current;
        first = start_theme->GetPartAt(start_theme->GetStart(), &time);
        Theme *index_theme = current;
        index_theme->SetIndex(index_theme->GetStart());
        next_time += time;
    } else {
        first = current->GetFirstPart();
    }
    GetNextPart(&state);
    if (state == NEXT_SAME_INDEX) {
        FadeOut();
    }
    no_resource = GNoResource;
    SND_fn_vMemCopySnd(&theme_param, param, sizeof(theme_param));
    if ((*current->GetResource())->volume < 0) {
        Theme *theme = current;
        theme_param.rVol_dB += (*theme->GetResource())->volume;
        if (theme_param.rVol_dB < SILENCE_VOLUME) {
            theme_param.rVol_dB = SILENCE_VOLUME;
        }
    }
    if (voice == NO_VOICE) {
        Theme *theme = current;
        voice = PlayTransition(*theme->GetResource(), *first->GetResource(),
                               no_resource, &theme_param, owner, priority, this);
    } else {
        if (UpdateTransition(voice, &theme_param)) {
            if (!SetNextTransition(voice, *first->GetResource())) {
                if (current) {
                    finished.AddLast(current);
                }
                current = 0;
                state = THEME_VOICE_ENDED;
            }
        } else {
            voice = NO_VOICE;
            return -1;
        }
    }
    Theme *new_playing = current;
    playing = new_playing;
    new_playing->SetActive(1);
    steps.AddFirst(ThemeStep(first, new_playing));
    part = first;
    last_part = first;
    return voice != NO_VOICE ? (long)voice : -1;
}

// ThemeVoice::IsThemeActive: whether a theme still plays; deletes it when it has ended
int ThemeVoice::IsThemeActive(Theme *theme)
{
    if (!theme) {
        return 0;
    }
    SoundList<Theme *>::Node *node = finished.Find(theme);
    if (node && !theme->IsRunning()) {
        SoundList<ThemeStep>::Node *position = steps.GetFirst();
        while (position) {
            SoundList<ThemeStep>::Node *step = position;
            if (SoundList<ThemeStep>::GetNext(position).theme == theme) {
                steps.Remove(step);
                break;
            }
        }
        delete theme;
        finished.Remove(node);
        return 0;
    }
    return 1;
}

// ThemeVoice::UpdateTheme: gives the current theme its new parameters
int ThemeVoice::UpdateTheme(Theme *theme, const VoiceParam *param, const MultiLayerControl *control)
{
    SoundList<Theme *>::Node *node = finished.Find(theme);
    int active;

    if (node && !theme->IsRunning()) {
        SoundList<ThemeStep>::Node *position = steps.GetFirst();
        while (position) {
            SoundList<ThemeStep>::Node *step = position;
            if (SoundList<ThemeStep>::GetNext(position).theme == theme) {
                steps.Remove(step);
                break;
            }
        }
        delete theme;
        finished.Remove(node);
        return 0;
    }
    if (theme == next) {
        return 1;
    }
    ThemeResource *resource = *theme->GetResource();
    VoiceParam theme_param;
    SND_fn_vMemCopySnd(&theme_param, param, sizeof(theme_param));
    if (resource->volume < 0) {
        theme_param.rVol_dB += resource->volume;
        if (theme_param.rVol_dB < SILENCE_VOLUME) {
            theme_param.rVol_dB = SILENCE_VOLUME;
        }
    }
    active = voice != NO_VOICE ? UpdateTransition(voice, &theme_param) : 0;
    if (!active) {
        voice = NO_VOICE;
        node = finished.Find(theme);
        if (node) {
            theme->SetActive(0);
            finished.Remove(node);
            return 0;
        }
        SoundList<ThemeStep>::Node *position = steps.GetFirst();
        while (position) {
            SoundList<ThemeStep>::Node *step = position;
            if (SoundList<ThemeStep>::GetNext(position).theme == theme) {
                steps.Remove(step);
                break;
            }
        }
        delete theme;
        if (theme == current) {
            current = 0;
        }
    }
    return active;
}

// ThemeVoice::PrepareNextPart: hands the part that follows to the renderer
void ThemeVoice::PrepareNextPart()
{
    int source;
    ThemePart *found = GetNextPart(&source);

    if (!found) {
        if (current) {
            finished.AddLast(current);
        }
        current = 0;
        state = THEME_VOICE_ENDED;
        return;
    }
    if (current) {
        if (source != NEXT_THEME_START && source != NEXT_SAME_INDEX) {
            last_part = part;
            part = found;
        } else {
            if (next->GetStart() != LAST_INDEX) {
                next->SetIndex(next->GetStart());
            } else if (source == NEXT_SAME_INDEX) {
                next->SetIndex(current->GetIndex() + 1);
            }
            last_part = part;
            part = found;
            previous = current;
            finished.AddLast(current);
            current = next;
            next = 0;
        }
        if (!SetNextTransition(voice, *found->GetResource())) {
            if (current) {
                finished.AddLast(current);
            }
            current = 0;
            state = THEME_VOICE_ENDED;
            return;
        }
        no_fade = 0;
        steps.AddFirst(ThemeStep(found, current));
    }
}

// ThemeVoice::HasTheme: whether a theme belongs to the voice
int ThemeVoice::HasTheme(Theme *theme)
{
    if (theme == current || theme == next || finished.Find(theme)) {
        return 1;
    }
    return 0;
}

// ThemeVoice::~ThemeVoice: stops the renderer's voice
ThemeVoice::~ThemeVoice()
{
    if (voice != NO_VOICE) {
        StopTransition(voice);
    }
    voice = NO_VOICE;
}

// ThemeVoice::IsActive: whether the current theme still plays
int ThemeVoice::IsActive()
{
    return IsThemeActive(current);
}

// ThemeVoice::StopTheme: stops the voice and deletes one of its themes
void ThemeVoice::StopTheme(Theme *theme)
{
    if (voice && voice != NO_VOICE) {
        StopTransition(voice);
        voice = NO_VOICE;
    }
    playing = 0;
    if (current) {
        current->End();
        finished.AddLast(current);
        current = 0;
    }
    if (next) {
        next->End();
        finished.AddLast(next);
        next = 0;
    }
    SoundList<Theme *>::Node *node = finished.Find(theme);
    if (node) {
        theme->End();
        SoundList<ThemeStep>::Node *position = steps.GetFirst();
        while (position) {
            SoundList<ThemeStep>::Node *step = position;
            if (SoundList<ThemeStep>::GetNext(position).theme == theme) {
                steps.Remove(step);
                break;
            }
        }
        delete theme;
        finished.Remove(node);
    }
    steps.Clear();
    state = THEME_VOICE_ENDED;
}

// ThemeVoice::ThemeVoice
ThemeVoice::ThemeVoice(long new_link, int new_linkable)
{
    voice = NO_VOICE;
    link = new_link;
    current = 0;
    playing = 0;
    next = 0;
    previous = 0;
    part = 0;
    last_part = 0;
    fade_pending = 0;
    faded = 0;
    no_fade = 0;
    next_time = 0;
    state = THEME_VOICE_NEW;
    linkable = new_linkable;
}
