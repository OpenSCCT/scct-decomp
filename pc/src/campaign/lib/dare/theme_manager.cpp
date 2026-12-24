// theme_manager.cpp -- the manager of the playing themes

#include "theme.h"
#include "theme_manager.h"

class SndManager;
SndManager *GetSoundManager();

// ThemeManager::operator new
void *ThemeManager::operator new(size_t size)
{
    return SND_fn_pvMallocSnd(size);
}

// ThemeManager::operator delete
void ThemeManager::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// OnNextPartNeeded: the renderer asks for the part that follows
void __stdcall OnNextPartNeeded(ThemeVoice *voice)
{
    ENTER_TOOL_LOCK(66);
    if (voice) {
        voice->PrepareNextPart();
    }
    QuitCriticalSectionTool();
}

// OnPartEnded: the renderer has finished a part
void __stdcall OnPartEnded(ThemeVoice *voice)
{
    ENTER_TOOL_LOCK(90);
    if (voice) {
        voice->PartEnded();
    }
    QuitCriticalSectionTool();
}

// ThemeManager::GetStates: lists the current and the next theme of every voice
void ThemeManager::GetStates(ThemeState *states, long count)
{
    ENTER_TOOL_LOCK(120);
    long i = 0;
    SoundList<ThemeVoice *>::Node *position = voices.GetFirst();

    while (i < count) {
        if (!position) {
            for (; i < count; i++) {
                states[i].theme_id = 0xffffffff;
                states[i].index = 0;
            }
            break;
        }
        ThemeVoice *voice = SoundList<ThemeVoice *>::GetNext(position);
        if (voice->IsActive()) {
            if (voice->GetCurrent()) {
                states[i].theme_id = (*voice->GetCurrent()->GetResource())->Id;
                states[i].index = voice->GetCurrent()->GetIndex();
                i++;
            }
            if (voice->GetNext()) {
                if (i >= count) {
                    break;
                }
                states[i].theme_id = (*voice->GetNext()->GetResource())->Id;
                states[i].index = -1;
                i++;
            }
        }
    }
    QuitCriticalSectionTool();
}

// ThemeManager::GetLinkedVoice: finds the voice whose theme the new one continues
ThemeVoice *ThemeManager::GetLinkedVoice(long link, int hardware)
{
    ENTER_TOOL_LOCK(172);
    if (link == -1) {
        QuitCriticalSectionTool();
        return 0;
    }
    SoundList<ThemeVoice *>::Node *position = voices.GetFirst();
    while (position) {
        ThemeVoice *voice = SoundList<ThemeVoice *>::GetNext(position);
        if (voice->GetLink() == link) {
            if (hardware || !voice->IsLinkable()) {
                SND_fn_vDisplayError(E_uwSndInvalidDynParamForResource, "Hardware Stream Tool Themes are not linkable, new theme will not start");
                voice = NO_THEME_VOICE;
            }
            QuitCriticalSectionTool();
            return voice;
        }
    }
    QuitCriticalSectionTool();
    return 0;
}

// ThemeManager::Play: starts a theme or hands it to the voice it is linked to
Theme *ThemeManager::Play(long link, ThemeResource *resource, const VoiceParam *param, void *owner, long priority)
{
    ENTER_TOOL_LOCK(230);
    GetSoundManager();
    int hardware = CanUseHardwareStream((tdstBlockResourceMem *)resource, param);
    ThemeVoice *voice = GetLinkedVoice(link, hardware);
    if (voice != NO_THEME_VOICE) {
        if (!voice) {
            voice = new ThemeVoice(link, !hardware);
            if (!voice) {
                goto failed;
            }
            voices.AddFirst(voice);
        }
        Theme *theme = new Theme(resource);
        if (!theme) {
            if (voice->IsEmpty()) {
                voices.Remove(voices.Find(voice));
                delete voice;
            }
            goto failed;
        }
        voice->SetTheme(theme, param);
        if (voice->GetState() == THEME_VOICE_NEW || voice->GetState() == THEME_VOICE_ENDED) {
            if (voice->Start(param, owner, priority) == -1) {
                goto failed;
            }
        }
        QuitCriticalSectionTool();
        return theme;
    }
failed:
    QuitCriticalSectionTool();
    return NO_THEME;
}

// ThemeManager::Stop: stops a theme
void ThemeManager::Stop(Theme *theme)
{
    ENTER_TOOL_LOCK(325);
    ThemeVoice *voice = FindVoice(theme);
    if (voice) {
        voice->StopTheme(theme);
        if (voice->IsEmpty()) {
            voices.Remove(voices.Find(voice));
            delete voice;
        }
    }
    QuitCriticalSectionTool();
}

// ThemeManager::Pause: pauses the voice of a theme
void ThemeManager::Pause(Theme *theme)
{
    ENTER_TOOL_LOCK(386);
    ThemeVoice *voice = FindVoice(theme);
    if (voice) {
        voice->Pause();
    }
    QuitCriticalSectionTool();
}

// ThemeManager::Resume: resumes the voice of a theme. It pauses it first and does not check the resumed voice.
void ThemeManager::Resume(Theme *theme)
{
    ENTER_TOOL_LOCK(417);
    ThemeVoice *voice = FindVoice(theme);
    if (voice) {
        voice->Pause();
    }
    voice->Resume();
    QuitCriticalSectionTool();
}

// ThemeManager::CheckFadeOuts: starts the fades that are due
void ThemeManager::CheckFadeOuts()
{
    ENTER_TOOL_LOCK(451);
    SoundList<ThemeVoice *>::Node *position = voices.GetFirst();
    while (position) {
        SoundList<ThemeVoice *>::GetNext(position)->CheckFadeOut();
    }
    QuitCriticalSectionTool();
}

// ThemeManager::IsActive: whether a theme still plays
int ThemeManager::IsActive(Theme *theme)
{
    ENTER_TOOL_LOCK(483);
    ThemeVoice *voice = theme ? FindVoice(theme) : 0;
    if (!voice) {
        QuitCriticalSectionTool();
        return 0;
    }
    int active = voice->IsThemeActive(theme);
    RemoveEmptyVoices();
    QuitCriticalSectionTool();
    return active;
}

// ThemeManager::FindVoice: finds the voice that plays a theme
ThemeVoice *ThemeManager::FindVoice(Theme *theme)
{
    ENTER_TOOL_LOCK(535);
    SoundList<ThemeVoice *>::Node *position = voices.GetFirst();
    while (position) {
        ThemeVoice *voice = SoundList<ThemeVoice *>::GetNext(position);
        if (voice->HasTheme(theme)) {
            QuitCriticalSectionTool();
            return voice;
        }
    }
    QuitCriticalSectionTool();
    return 0;
}

// ThemeManager::Update: gives a theme its new parameters
int ThemeManager::Update(Theme *theme, const VoiceParam *param, const MultiLayerControl *control)
{
    ENTER_TOOL_LOCK(577);
    ThemeVoice *voice = theme ? FindVoice(theme) : 0;
    if (!voice) {
        QuitCriticalSectionTool();
        return 0;
    }
    int active = voice->UpdateTheme(theme, param, control);
    RemoveEmptyVoices();
    QuitCriticalSectionTool();
    return active;
}

// ThemeManager::RemoveEmptyVoices: deletes the voices that have no theme left
void ThemeManager::RemoveEmptyVoices()
{
    ENTER_TOOL_LOCK(621);
    SoundList<ThemeVoice *>::Node *position = voices.GetFirst();
    while (position) {
        SoundList<ThemeVoice *>::Node *node = position;
        ThemeVoice *voice = SoundList<ThemeVoice *>::GetNext(position);
        if (voice->IsEmpty()) {
            voices.Remove(node);
            delete voice;
        }
    }
    QuitCriticalSectionTool();
}

// ThemeManager::GetTime: the time a theme has played
long ThemeManager::GetTime(Theme *theme)
{
    ENTER_TOOL_LOCK(666);
    ThemeVoice *voice = FindVoice(theme);
    QuitCriticalSectionTool();
    if (voice) {
        return voice->GetTime(theme);
    }
    return NO_TIME;
}

// ThemeManager::ThemeManager: the manager starts without voices
ThemeManager::ThemeManager()
{
}

// ThemeManager::~ThemeManager: frees the list of voices
ThemeManager::~ThemeManager()
{
}
